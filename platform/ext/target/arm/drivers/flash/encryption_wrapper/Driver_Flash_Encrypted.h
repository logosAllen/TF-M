/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 */

#ifndef __DRIVER_FLASH_ENCRYPTED_H__
#define __DRIVER_FLASH_ENCRYPTED_H__

#include "Driver_Flash_Common.h"
#include "cc3xx_drv.h"
#include "cc3xx_endian_helpers.h"

/*
 * The encryption flash driver is a wrapper over an existing flash
 * driver.
 * To use this, a proper ARM_DRIVER_FLASH needs to be defined that
 * handles the flash accesses, and then that flash driver can be
 * used to initialize this encryption flash driver.
 *
 * As an example:
 *
 * ```
 * static struct arm_strata_flash_dev_t ARM_FLASH0_DEV = {
 *     .dev    = &FLASH0_DEV,
 *     .data   = &ARM_FLASH0_DEV_DATA
 * };
 *
 * static struct encryption_wrapper_flash_dev_t ARM_FLASH1_DEV = {
 *     .flash_driver    = &Driver_FLASH0,
 *     .data   = &ARM_FLASH0_DEV_DATA
 *     .get_encryption_key = get_encryption_key,
 *     .get_iv = get_iv,
 *     .get_offset_in_flash = NULL
 * };
 *
 * ARM_FLASH_ENCRYPTION_WRAPPER(ARM_FLASH1_DEV, Driver_FLASH1);
 * ```
 *
 * The encryption driver uses the real flash driver to read out the
 * data from flash then the CC3xx crypto accelerator is used to do
 * the encryption and decryption.
 *
 */

/*
 * ARM FLASH device structure
 */
struct encryption_wrapper_flash_dev_t {
    ARM_DRIVER_FLASH *flash_driver;
    ARM_FLASH_INFO *data;
    /* Platform-specific method to get the encryption key */
    uint32_t (*get_encryption_key)(uint8_t key_buf[], size_t *key_buf_len);
    /* Platform-specific method to get the AES initial vector. IV is always 16 bytes long for CC3xx */
    uint32_t (*get_iv)(uint32_t iv[]);

    /*
     * Platform-specific method to handle offset calculation in the flash.
     * One example is when ATU is used and the flash driver receives a logical
     * address.
     *
     * Can be NULL if the CMSIS driver caller already uses the correct offset.
     */
    uint32_t (*get_offset_in_flash)(uint32_t addr);
};

static inline int32_t Flash_Driver_Decrypted_Read(struct encryption_wrapper_flash_dev_t *flash_dev,
                                                            uint32_t addr, void *data, uint32_t cnt)
{
    int32_t ret_val = 0;
    uint32_t blk_num = addr / AES_BLOCK_SIZE;
    uint32_t offset_in_blk = addr % AES_BLOCK_SIZE;
    uint32_t remaining = cnt;
    uint32_t out_pos = 0;
    uint8_t key_buf[32];
    size_t key_buf_len = sizeof(key_buf);
    uint32_t offset_in_flash_device;
    uint32_t iv[4];
    uint8_t temp_buff[AES_BLOCK_SIZE];

    if (!flash_dev || !flash_dev->flash_driver ||
        !data || !flash_dev->get_encryption_key ||
        !flash_dev->get_iv) {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (flash_dev->get_iv(iv)) {
        return ARM_DRIVER_ERROR;
    }

    if (flash_dev->get_encryption_key(key_buf, &key_buf_len)) {
        return ARM_DRIVER_ERROR;
    }

    if (flash_dev->get_offset_in_flash) {
        offset_in_flash_device = flash_dev->get_offset_in_flash(addr);
        iv[3] = bswap_32(offset_in_flash_device / AES_BLOCK_SIZE);
    } else {
        /*
         * In this case addr is already the correct offset in the flash
         * device and blk_num is already calculated from that.
         */
        iv[3] = bswap_32(blk_num);
    }

    if (cc3xx_lowlevel_aes_init(CC3XX_AES_DIRECTION_DECRYPT, CC3XX_AES_MODE_CTR,
                                CC3XX_AES_KEY_ID_USER_KEY, key_buf,
                                CC3XX_AES_KEYSIZE_256, iv, 16) != CC3XX_ERR_SUCCESS) {
        ret_val = ARM_DRIVER_ERROR;
        goto wipe_key_buf;
    }

    if (offset_in_blk != 0) {
        uint8_t copy_len = AES_BLOCK_SIZE - offset_in_blk;
        copy_len = copy_len > remaining ? remaining : copy_len;

        if (AES_BLOCK_SIZE != flash_dev->flash_driver->ReadData(blk_num * AES_BLOCK_SIZE, temp_buff, AES_BLOCK_SIZE)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }
        cc3xx_lowlevel_aes_set_output_buffer(temp_buff, AES_BLOCK_SIZE);
        if (cc3xx_lowlevel_aes_update(temp_buff, AES_BLOCK_SIZE)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }

        memcpy((uint8_t *)data, &temp_buff[offset_in_blk], copy_len);

        remaining -= copy_len;
        out_pos += copy_len;
        blk_num++;
    }

    if (remaining != flash_dev->flash_driver->ReadData(blk_num * AES_BLOCK_SIZE, (uint8_t *)data + out_pos, remaining)) {
        ret_val = ARM_DRIVER_ERROR;
        goto cleanup;
    }

    cc3xx_lowlevel_aes_set_output_buffer((uint8_t *)data + out_pos, remaining);
    if (cc3xx_lowlevel_aes_update((uint8_t *)data + out_pos, remaining)) {
        ret_val = ARM_DRIVER_ERROR;
        goto cleanup;
    }
    cc3xx_lowlevel_aes_finish(NULL, NULL);

    ret_val = cnt;

cleanup:
    cc3xx_lowlevel_aes_uninit();
wipe_key_buf:
    memset(key_buf, 0, key_buf_len);

    return ret_val;
}

static inline int32_t Flash_Driver_Encrypted_ProgramData(struct encryption_wrapper_flash_dev_t *flash_dev,
                                                            uint32_t addr, void *data, uint32_t cnt)
{
    int32_t ret_val = 0;
    uint32_t blk_num = addr / AES_BLOCK_SIZE;
    uint32_t offset_in_blk = addr % AES_BLOCK_SIZE;
    uint32_t remaining = cnt;
    uint32_t in_pos = 0;
    uint8_t key_buf[32];
    uint8_t temp_ciphertext[AES_BLOCK_SIZE];
    uint8_t padded_plaintext[AES_BLOCK_SIZE];
    size_t key_buf_len = sizeof(key_buf);
    uint32_t offset_in_flash_device;
    uint32_t iv[4];

    if (!flash_dev || !flash_dev->flash_driver ||
        !data || !flash_dev->get_encryption_key ||
        !flash_dev->get_iv) {
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    if (flash_dev->get_iv(iv)) {
        return ARM_DRIVER_ERROR;
    }

    if (flash_dev->get_encryption_key(key_buf, &key_buf_len)) {
        return ARM_DRIVER_ERROR;
    }

    if (flash_dev->get_offset_in_flash) {
        offset_in_flash_device = flash_dev->get_offset_in_flash(addr);
        iv[3] = bswap_32(offset_in_flash_device / AES_BLOCK_SIZE);
    } else {
        /*
         * In this case addr is already the correct offset in the flash
         * device and blk_num is already calculated from that.
         */
        iv[3] = bswap_32(blk_num);
    }

    if (cc3xx_lowlevel_aes_init(CC3XX_AES_DIRECTION_ENCRYPT, CC3XX_AES_MODE_CTR,
                                CC3XX_AES_KEY_ID_USER_KEY, key_buf,
                                CC3XX_AES_KEYSIZE_256, iv, 16) != CC3XX_ERR_SUCCESS) {
        ret_val = ARM_DRIVER_ERROR;
        goto wipe_key_buf;
    }

    if (offset_in_blk != 0) {
        uint8_t copy_len = AES_BLOCK_SIZE - offset_in_blk;
        copy_len = copy_len > remaining ? remaining : copy_len;

        memcpy(&padded_plaintext[offset_in_blk], data, copy_len);

        cc3xx_lowlevel_aes_set_output_buffer(temp_ciphertext, AES_BLOCK_SIZE);
        if (cc3xx_lowlevel_aes_update(padded_plaintext, AES_BLOCK_SIZE)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }

        if (copy_len != flash_dev->flash_driver->ProgramData(blk_num * AES_BLOCK_SIZE + offset_in_blk, &temp_ciphertext[offset_in_blk], copy_len)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }

        remaining -= copy_len;
        in_pos += copy_len;
        blk_num++;
    }

    while (remaining > AES_BLOCK_SIZE) {
        cc3xx_lowlevel_aes_set_output_buffer(temp_ciphertext, AES_BLOCK_SIZE);
        if (cc3xx_lowlevel_aes_update(&data[in_pos], AES_BLOCK_SIZE)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }
        if (AES_BLOCK_SIZE != flash_dev->flash_driver->ProgramData(blk_num * AES_BLOCK_SIZE, temp_ciphertext, AES_BLOCK_SIZE)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }

        remaining -= AES_BLOCK_SIZE;
        in_pos += AES_BLOCK_SIZE;
        blk_num++;
    }

    if (remaining) {
        cc3xx_lowlevel_aes_set_output_buffer(temp_ciphertext, AES_BLOCK_SIZE);
        if (cc3xx_lowlevel_aes_update(&data[in_pos], remaining)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }
        cc3xx_lowlevel_aes_finish(NULL, NULL);
        if (remaining != flash_dev->flash_driver->ProgramData(blk_num * AES_BLOCK_SIZE, temp_ciphertext, remaining)) {
            ret_val = ARM_DRIVER_ERROR;
            goto cleanup;
        }
    }

    ret_val = cnt;

cleanup:
    cc3xx_lowlevel_aes_uninit();
wipe_key_buf:
    memset(key_buf, 0, key_buf_len);

    return ret_val;
}

/*
 * \brief Macro for STRATA Flash Driver
 *
 * \param[in]  FLASH_DEV          Native driver device
 *                                \ref arm_strata_flash_dev_t
 * \param[out] FLASH_DRIVER_NAME  Resulting Driver name
 */
#define ARM_FLASH_ENCRYPTION_WRAPPER(FLASH_DEV, FLASH_DRIVER_NAME)            \
static int32_t FLASH_DRIVER_NAME##_Initialize(                                \
                                            ARM_Flash_SignalEvent_t cb_event) \
{                                                                             \
    return FLASH_DEV.flash_driver->Initialize(cb_event);                      \
}                                                                             \
                                                                              \
static int32_t FLASH_DRIVER_NAME##_ReadData(uint32_t addr,                    \
                                            void *data,                       \
                                            uint32_t cnt)                     \
{                                                                             \
    return Flash_Driver_Decrypted_Read(&FLASH_DEV, addr, data, cnt);          \
}                                                                             \
                                                                              \
static int32_t FLASH_DRIVER_NAME##_ProgramData(uint32_t addr,                 \
                                               const void *data,              \
                                               uint32_t cnt)                  \
{                                                                             \
    Flash_Driver_Encrypted_ProgramData(&FLASH_DEV, addr, data, cnt);          \
    return cnt;                                                               \
}                                                                             \
                                                                              \
static int32_t FLASH_DRIVER_NAME##_EraseSector(uint32_t addr)                 \
{                                                                             \
    return FLASH_DEV.flash_driver->EraseSector(addr);                         \
}                                                                             \
                                                                              \
static int32_t FLASH_DRIVER_NAME##_EraseChip(void)                            \
{                                                                             \
    return FLASH_DEV.flash_driver->EraseChip();                               \
}                                                                             \
                                                                              \
static ARM_FLASH_INFO* FLASH_DRIVER_NAME##_GetInfo(void)                      \
{                                                                             \
    return FLASH_DEV.data;                                                    \
}                                                                             \
                                                                              \
ARM_DRIVER_FLASH FLASH_DRIVER_NAME = {                                        \
    ARM_Flash_GetVersion,                                                     \
    ARM_Driver_GetCapabilities,                                               \
    FLASH_DRIVER_NAME##_Initialize,                                           \
    ARM_Flash_Uninitialize,                                                   \
    ARM_Flash_PowerControl,                                                   \
    FLASH_DRIVER_NAME##_ReadData,                                             \
    FLASH_DRIVER_NAME##_ProgramData,                                          \
    FLASH_DRIVER_NAME##_EraseSector,                                          \
    FLASH_DRIVER_NAME##_EraseChip,                                            \
    ARM_Flash_GetStatus,                                                      \
    FLASH_DRIVER_NAME##_GetInfo                                               \
}

#endif /* __DRIVER_FLASH_ENCRYPTED_H__ */
