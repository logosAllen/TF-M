/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 */

#include "runtime_flash_encryption.h"
#include "cc3xx_drv.h"
#include "cc3xx_endian_helpers.h"
#include "platform_base_address.h"
#include "host_base_address.h"
#include "Driver_Flash.h"
#include "flash_layout.h"
#include "cmsis_compiler.h"
#include "tfm_log.h"

/* Keep it a multiple of the AES_BLOCK_SIZE */
#define ENCRYPT_BUFFER_SIZE (AES_BLOCK_SIZE)

/*
 * Should be the normal flash driver that does not do encryption,
 * defined in the platform-specific flash_layout.h file.
 */
extern ARM_DRIVER_FLASH NON_ENCRYPTION_FLASH_DEV_NAME;

static const uint32_t data_width_byte[3] = {
    sizeof(uint8_t),
    sizeof(uint16_t),
    sizeof(uint32_t),
};

#ifdef PLATFORM_DEFAULT_RUNTIME_FLASH_ENCRYPTION_HOOKS
fih_int boot_platform_get_runtime_encryption_iv(uint32_t iv[])
{
    WARN("RUNTIME_FLASH_ENCRYPTION is set, but dummy IV is used\r\n");

    if (!iv) {
        FIH_RET(FIH_FAILURE);
    }
    iv[0] = 0x12345678;
    iv[1] = 0x87654321;

    FIH_RET(FIH_SUCCESS);
}

fih_int boot_platform_get_runtime_encryption_key(uint8_t key_buf[], size_t *key_buf_len)
{
    WARN("RUNTIME_FLASH_ENCRYPTION is set, but dummy encryption key is used\r\n");

    if (!key_buf || !key_buf_len) {
        FIH_RET(FIH_FAILURE);
    }

    if (*key_buf_len < 32) {
        FIH_RET(FIH_FAILURE);
    }

    for (uint32_t i = 0; i < 32; i++) {
        key_buf[i] = i;
    }

    *key_buf_len = 32;

    FIH_RET(FIH_SUCCESS);
}

fih_int boot_platform_post_runtime_flash_encryption(void)
{
    /* Optionally set flags to show that the initial encryption is done. */

    FIH_RET(FIH_SUCCESS);
}
#endif /* PLATFORM_DEFAULT_RUNTIME_FLASH_ENCRYPTION_HOOKS */

static uint32_t get_flash_size(void)
{
    ARM_FLASH_INFO *flash_info = NON_ENCRYPTION_FLASH_DEV_NAME.GetInfo();

    if (!flash_info) {
        ERROR("Could not get flash's info\r\n");
        return 0;
    }

    if (flash_info->sector_size == 0) {
        ERROR("Flash sector size is not set\r\n");
        return 0;
    }

    return flash_info->sector_size * flash_info->sector_count;
}

fih_int encrypt_flash(void)
{
    cc3xx_err_t cc3xx_err;
    uint8_t temp_block_buf[ENCRYPT_BUFFER_SIZE];
    uint32_t remaining;
    uint32_t rc;
    uint8_t key_buf[32];
    uint32_t offset = 0;
    fih_int ret_val = FIH_SUCCESS;

    /*
     * IV's size is 16 bytes for CC3xx.
     * Only the upper 64 bits is used as IV, the rest is coming from the block index
     */
    uint32_t iv[4];
    size_t key_buf_len = sizeof(key_buf);

    ARM_FLASH_CAPABILITIES DriverCapabilities = NON_ENCRYPTION_FLASH_DEV_NAME.GetCapabilities();
    uint8_t data_width = data_width_byte[DriverCapabilities.data_width];

    remaining = get_flash_size();
    if (remaining == 0) {
        FIH_RET(FIH_FAILURE);
    }

    FIH_CALL(boot_platform_get_runtime_encryption_key, ret_val, key_buf, &key_buf_len);
    if (fih_not_eq(ret_val, FIH_SUCCESS)) {
        ret_val = FIH_FAILURE;
        goto wipe_key_buf;
    }
    FIH_CALL(boot_platform_get_runtime_encryption_iv, ret_val, iv);
    if (fih_not_eq(ret_val, FIH_SUCCESS)) {
        ret_val = FIH_FAILURE;
        goto wipe_key_buf;
    }

    cc3xx_err = cc3xx_lowlevel_aes_init(CC3XX_AES_DIRECTION_ENCRYPT, CC3XX_AES_MODE_CTR,
                         CC3XX_AES_KEY_ID_USER_KEY,
                         key_buf,
                         CC3XX_AES_KEYSIZE_256, iv, 16);

    while (remaining >= ENCRYPT_BUFFER_SIZE) {
        rc = NON_ENCRYPTION_FLASH_DEV_NAME.ReadData(offset, (void *)temp_block_buf,
                                    ENCRYPT_BUFFER_SIZE / data_width);
        if (rc != (ENCRYPT_BUFFER_SIZE / data_width)) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }

        cc3xx_lowlevel_aes_set_output_buffer(temp_block_buf, ENCRYPT_BUFFER_SIZE);
        cc3xx_err = cc3xx_lowlevel_aes_update(temp_block_buf, ENCRYPT_BUFFER_SIZE);
        if (cc3xx_err != 0) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }

        rc = NON_ENCRYPTION_FLASH_DEV_NAME.ProgramData(offset, (void *)temp_block_buf,
                                    ENCRYPT_BUFFER_SIZE / data_width);
        if (rc != (ENCRYPT_BUFFER_SIZE / data_width)) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }

        remaining -= ENCRYPT_BUFFER_SIZE;
        offset += ENCRYPT_BUFFER_SIZE;
    }

    if (remaining) {
        rc = NON_ENCRYPTION_FLASH_DEV_NAME.ReadData(offset, (void *)temp_block_buf,
                                    remaining / data_width);
        if (rc != (remaining / data_width)) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }
        /* Still encrypt the whole block, but only write back the real part to the flash */
        cc3xx_lowlevel_aes_set_output_buffer(temp_block_buf, remaining);
        cc3xx_err = cc3xx_lowlevel_aes_update(temp_block_buf, remaining);
        if (cc3xx_err != 0) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }

        cc3xx_err = cc3xx_lowlevel_aes_finish(NULL, NULL);
        if (cc3xx_err != 0) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }

        rc = NON_ENCRYPTION_FLASH_DEV_NAME.ProgramData(offset, (void *)temp_block_buf,
                                    remaining / data_width);
        if (rc != (remaining / data_width)) {
            ret_val = FIH_FAILURE;
            goto cleanup;
        }
    }

    cc3xx_lowlevel_aes_uninit();
    boot_platform_post_runtime_flash_encryption();

cleanup:
    cc3xx_lowlevel_aes_uninit();
wipe_key_buf:
    memset(key_buf, 0, key_buf_len);

    FIH_RET(ret_val);
}

