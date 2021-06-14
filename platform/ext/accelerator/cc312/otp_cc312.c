/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_plat_otp.h"

#include "cmsis_compiler.h"
#include "dx_reg_base_host.h"
#include "tfm_attest_hal.h"

__PACKED_STRUCT plat_otp_layout_t {
    uint8_t huk[32];
    uint8_t icv_provisioning_key[16];
    uint8_t icv_code_encryption_key[16];
    __PACKED_STRUCT {
        uint8_t huk_zero_bits;
        uint8_t kpicv_zero_bits;
        uint8_t kceicv_zero_bits;
        uint8_t hbk0_zero_bits;
    } icv_programmed_flags;
    __PACKED_UNION {
        /* rot_public_key is used for the IAK */
        uint8_t rot_public_key[32];
        __PACKED_STRUCT {
            uint8_t icv_rot_public_key[16];
            uint8_t oem_rot_public_key[16];
        };
    };
    uint8_t oem_provisioning_secret[16];
    uint8_t oem_code_encryption_key[16];
    __PACKED_STRUCT {
        uint8_t hbk1_zero_bits;
        uint8_t kcp_zero_bits;
        uint8_t kce_zero_bits;
        uint8_t rma_flags;
    } oem_programmed_flags;
    __PACKED_UNION {
        uint8_t nv_counter[20];
        __PACKED_STRUCT {
            uint8_t icv_nv_counter[8];
            uint8_t oem_nv_counter[12];
        };
    };
    uint8_t general_purpose_configuration_flags[16];
    uint8_t dcu_debug_lock_mask[16];
    /* The user area starts here */
    __PACKED_STRUCT {
        __PACKED_STRUCT{
            uint16_t boot_seed_bits_set;
            uint16_t implementation_id_bits_set;
            uint16_t hw_version_bits_set;
            uint16_t verification_service_url_bits_set;
            uint16_t profile_definition_bits_set;
            uint16_t iak_len_bits_set;
            uint16_t iak_type_bits_set;
            uint16_t iak_id_bits_set;
            uint16_t bl2_rotpk_bits_set[MCUBOOT_IMAGE_NUMBER];
        };

        uint8_t iak_len[4];
        uint8_t iak_type[4];
        uint8_t iak_id[32];

        uint8_t boot_seed[32];
        uint8_t implementation_id[32];
        uint8_t hw_version[18];
        uint8_t verification_service_url[32];
        uint8_t profile_definition[32];

        uint8_t bl2_rotpk[MCUBOOT_IMAGE_NUMBER][32];
        uint8_t bl2_nv_counter[MCUBOOT_IMAGE_NUMBER][64];
    };
};

static struct plat_otp_layout_t *otp =
    (struct plat_otp_layout_t*)(DX_BASE_CC + 0x2000);

static enum tfm_plat_err_t otp_read(const uint8_t *addr, size_t size,
                                    size_t out_len, uint8_t *out)
{
    uint32_t* word_ptr;
    uint32_t word;
    uint32_t alignment_offset;
    uint8_t out_done;
    size_t copy_size;

    if (size < out_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    for(out_done = 0; out_done < out_len;) {
        alignment_offset = ((uint32_t)addr + out_done) & 0x3;
        word_ptr = (uint32_t*)(addr + out_done - alignment_offset);

        word = *word_ptr;

        copy_size = sizeof(word) - alignment_offset;
        if (out_done + copy_size > out_len) {
            copy_size = out_len - out_done;
        }


        memcpy(out + out_done, ((uint8_t*)&word) + alignment_offset, copy_size);
        out_done += copy_size;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

void wait_until_otp_programming_completes(void) {
    /* Read the AIB_FUSE_PROG_COMPLETED register until it has bit 1 set */
    while (! (*((volatile uint32_t*)(DX_BASE_CC + 0x1F04)) & 1)) {}
}

static uint32_t count_buffer_zero_bits(const uint8_t* buf, size_t size) {
    size_t byte_index;
    uint8_t byte;
    uint32_t one_count = 0;

    for (byte_index = 0; byte_index < size; byte_index++) {
        byte = buf[byte_index];
        for (int bit_index = 0; bit_index < 8; bit_index++) {
            one_count += (byte >> bit_index) & 1;
        }
    }

    return (size * 8) - one_count;
}

static uint32_t count_otp_zero_bits(const uint8_t* addr, size_t size) {
    uint8_t buf[size];

    otp_read(addr, size, sizeof(buf), buf);
    return count_buffer_zero_bits(buf, size);
}

static enum tfm_plat_err_t otp_write(uint8_t *addr, size_t size,
                                    size_t in_len, const uint8_t *in,
                                    uint8_t* zero_byte_buf)
{
    enum tfm_plat_err_t err;
    uint32_t* word_ptr;
    uint32_t current_word;
    uint32_t word;
    uint32_t alignment_offset;
    uint8_t in_done = 0;
    size_t copy_size;
    uint16_t zero_count;

    if (size < in_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    /* First iterate through and check all values are valid (will not require a
     * 1 bit to be unset)
     */
    for(in_done = 0; in_done < in_len;) {
        alignment_offset = ((uint32_t)addr + in_done) & 0x3;
        word_ptr = (uint32_t*)(addr + in_done - alignment_offset);

        current_word = *word_ptr;
        word = 0;

        copy_size = sizeof(word) - alignment_offset;
        if (in_done + copy_size > in_len) {
            copy_size = in_len - in_done;
        }

        memcpy(((uint8_t*)&word) + alignment_offset, in + in_done, copy_size);
        word |= current_word;

        if (memcmp(((uint8_t*)&word) + alignment_offset, in + in_done, copy_size)) {
            return TFM_PLAT_ERR_INVALID_INPUT;
        }

        in_done += copy_size;
    }

    /* If the caller supplied a zero-count buf, set that. Do this before setting
     * the OTP in case the zero_count buffer write fails.
     */
    if (zero_byte_buf != NULL) {
        zero_count = count_buffer_zero_bits(in, in_len);

        err = otp_write(zero_byte_buf, 2, sizeof(zero_count), (uint8_t*)&zero_count, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    /* Actually set the OTP */
    for(in_done = 0; in_done < in_len;) {
        alignment_offset = ((uint32_t)addr + in_done) & 0x3;
        word_ptr = (uint32_t*)(addr + in_done - alignment_offset);

        word = *word_ptr;

        copy_size = sizeof(word) - alignment_offset;
        if (in_done + copy_size > in_len) {
            copy_size = in_len - in_done;
        }

        memcpy(((uint8_t*)&word) + alignment_offset, in + in_done, copy_size);

        *word_ptr = word;
        wait_until_otp_programming_completes();

        in_done += copy_size;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t verify_zero_bits_set(uint8_t *buf, size_t buf_len,
                                         uint8_t* zero_count_buf)
{
    enum tfm_plat_err_t err;
    uint16_t zero_count;

    if (buf_len > (UINT8_MAX / 8)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    err = otp_read(zero_count_buf, 1, sizeof(zero_count), (uint8_t*)&zero_count);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (zero_count != count_otp_zero_bits(buf, buf_len)) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t check_keys_for_tampering(void)
{
    size_t idx;
    enum tfm_plat_err_t err;

    err = verify_zero_bits_set(otp->boot_seed,
                               sizeof(otp->boot_seed),
                               (uint8_t*)&otp->boot_seed_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->implementation_id,
                               sizeof(otp->implementation_id),
                               (uint8_t*)&otp->implementation_id_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->hw_version,
                               sizeof(otp->hw_version),
                               (uint8_t*)&otp->hw_version_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->verification_service_url,
                               sizeof(otp->verification_service_url),
                               (uint8_t*)&otp->verification_service_url_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->profile_definition,
                               sizeof(otp->profile_definition),
                               (uint8_t*)&otp->profile_definition_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->iak_len,
                               sizeof(otp->iak_len),
                               (uint8_t*)&otp->iak_len_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->iak_type,
                               sizeof(otp->iak_type),
                               (uint8_t*)&otp->iak_type_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = verify_zero_bits_set(otp->iak_id,
                               sizeof(otp->iak_id),
                               (uint8_t*)&otp->iak_id_bits_set);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    for(idx = 0; idx < MCUBOOT_IMAGE_NUMBER; idx++) {
        err = verify_zero_bits_set(otp->bl2_rotpk[idx],
                                   sizeof(otp->bl2_rotpk_bits_set[idx]),
                                   (uint8_t*)&otp->bl2_rotpk_bits_set[idx]);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t otp_read_lcs(size_t out_len, uint8_t *out) {
    uint32_t cc_lcs;
    uint32_t *lcs = (uint32_t*)out;

    cc_lcs = *((volatile uint32_t*)(DX_BASE_CC + 0x01F14)) & 0x7;

    if (out_len != sizeof(uint32_t)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    switch (cc_lcs) {
        case 0x0:
            *lcs = TFM_SLC_ASSEMBLY_AND_TEST;
            return TFM_PLAT_ERR_SUCCESS;
        case 0x1:
            *lcs = TFM_SLC_PSA_ROT_PROVISIONING;
            return TFM_PLAT_ERR_SUCCESS;
        case 0x5:
            *lcs = TFM_SLC_SECURED;
            return TFM_PLAT_ERR_SUCCESS;
        case 0x7:
            *lcs = TFM_SLC_DECOMMISSIONED;
            return TFM_PLAT_ERR_SUCCESS;
        default:
            *lcs = TFM_SLC_UNKNOWN;
            return TFM_PLAT_ERR_SYSTEM_ERR;
    }
}

enum tfm_plat_err_t tfm_plat_otp_init(void)
{
    uint32_t otp_size;
    uint32_t lcs;
    enum tfm_plat_err_t err;


    /* Wait for the NVM system to become idle */
    while (! (*((volatile uint32_t*)(DX_BASE_CC + 0x1F10)) & 1)) {}

    /* Read the OTP_ADDR_WIDTH_DEF register, and use it to calculate how much
     * OTP is present. ADDR_WIDTH measures in words, so do byte conversion by
     * adding 2.
     */
    otp_size = 1 << (*((uint32_t*)(DX_BASE_CC + 0x1F2C)) + 2);
    if(sizeof(struct plat_otp_layout_t) > otp_size) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    /* If we are in SE LCS, check keys for tampering. Only applies to keys in
     * the user storage area, since the others are checked for tampering by HW
     */
    otp_read_lcs(sizeof(lcs), (uint8_t*)&lcs);
    if (lcs == TFM_SLC_SECURED) {
        err = check_keys_for_tampering();
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t tfm_plat_otp_read(tfm_otp_element_id_t id, size_t out_len,
                                      uint8_t *out)
{
    switch (id) {
        case PLAT_OTP_ID_HUK:
            return otp_read(otp->huk, sizeof(otp->huk), out_len, out);
        case PLAT_OTP_ID_IAK:
            return otp_read(otp->rot_public_key,
                            sizeof(otp->rot_public_key), out_len, out);

        case PLAT_OTP_ID_BOOT_SEED:
            return otp_read(otp->boot_seed, sizeof(otp->boot_seed), out_len,
                            out);
        case PLAT_OTP_ID_LCS:
            return otp_read_lcs(out_len, out);
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            return otp_read(otp->implementation_id,
                            sizeof(otp->implementation_id), out_len, out);
        case PLAT_OTP_ID_HW_VERSION:
            return otp_read(otp->hw_version, sizeof(otp->hw_version), out_len,
                            out);
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            return otp_read(otp->verification_service_url,
                            sizeof(otp->verification_service_url), out_len,
                            out);
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            return otp_read(otp->profile_definition,
                            sizeof(otp->profile_definition), out_len, out);

        case PLAT_OTP_ID_IAK_LEN:
            return otp_read(otp->iak_len,
                            sizeof(otp->iak_len), out_len, out);
        case PLAT_OTP_ID_IAK_TYPE:
            return otp_read(otp->iak_type,
                            sizeof(otp->iak_type), out_len, out);
        case PLAT_OTP_ID_IAK_ID:
            return otp_read(otp->iak_id,
                            sizeof(otp->iak_id), out_len, out);

        case PLAT_OTP_ID_BL2_ROTPK_0:
            return otp_read(otp->bl2_rotpk[0], sizeof(otp->bl2_rotpk[0]), out_len,
                            out);
        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            return otp_read(otp->bl2_nv_counter[0],
                            sizeof(otp->bl2_nv_counter[0]), out_len, out);

#if MCUBOOT_IMAGE_NUMBER >= 2
        case PLAT_OTP_ID_BL2_ROTPK_1:
            return otp_read(otp->bl2_rotpk[1], sizeof(otp->bl2_rotpk[1]), out_len,
                            out);
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            return otp_read(otp->bl2_nv_counter[1],
                            sizeof(otp->bl2_nv_counter[1]), out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 2 */

#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            return otp_read(otp->bl2_rotpk[2], sizeof(otp->bl2_rotpk[2]), out_len,
                            out);
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            return otp_read(otp->bl2_nv_counter[2],
                            sizeof(otp->bl2_nv_counter[2]), out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            return otp_read(otp->bl2_rotpk[3], sizeof(otp->bl2_rotpk[3]), out_len,
                            out);
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            return otp_read(otp->bl2_nv_counter[3],
                            sizeof(otp->bl2_nv_counter[3]), out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            return TFM_PLAT_ERR_UNSUPPORTED;

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

static enum tfm_plat_err_t otp_write_lcs(size_t in_len, const uint8_t *in)
{
    /* Writing the LCS for the CC312 means doing a HW state transition. We need
     * to reboot to apply this, but first some data about keys we're not using
     * needs to be written.
     */
    uint32_t lcs;
    enum tfm_security_lifecycle_t new_lcs = *(uint32_t*)in;
    enum tfm_plat_err_t err;
    uint8_t bits_set;

    if (in_len != sizeof(lcs)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    err = otp_read_lcs(sizeof(lcs), (uint8_t*)&lcs);
    if(err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (lcs == TFM_SLC_ASSEMBLY_AND_TEST) {
        if (new_lcs != TFM_SLC_PSA_ROT_PROVISIONING) {
            return TFM_PLAT_ERR_INVALID_INPUT;
        }

        /* Test to see if the HUK has been written yet, as this is the trigger
         * for the LCS transition. Test to see if the zero count has been
         * written.
         */
        err = otp_read(&otp->icv_programmed_flags.huk_zero_bits,
                       sizeof(otp->icv_programmed_flags.huk_zero_bits),
                       sizeof(bits_set), &bits_set);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        if (bits_set == 0) {
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }

        /* Set the "not used" bit" for each key */
        bits_set = 0x80;

        err = otp_write(&otp->icv_programmed_flags.kpicv_zero_bits,
                       sizeof(otp->icv_programmed_flags.kpicv_zero_bits),
                       sizeof(bits_set), &bits_set, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = otp_write(&otp->icv_programmed_flags.kceicv_zero_bits,
                       sizeof(otp->icv_programmed_flags.kceicv_zero_bits),
                       sizeof(bits_set), &bits_set, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = otp_write(&otp->icv_programmed_flags.hbk0_zero_bits,
                       sizeof(otp->icv_programmed_flags.hbk0_zero_bits),
                       sizeof(bits_set), &bits_set, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    } else if (lcs == TFM_SLC_PSA_ROT_PROVISIONING) {
        if (new_lcs != TFM_SLC_SECURED) {
            return TFM_PLAT_ERR_INVALID_INPUT;
        }

        /* Test to see if the IAK has been written yet, as this is the trigger
         * for the LCS transition. Test to see if the zero count has been
         * written.
         */
        err = otp_read(&otp->oem_programmed_flags.hbk1_zero_bits,
                       sizeof(otp->oem_programmed_flags.hbk1_zero_bits),
                       sizeof(bits_set), &bits_set);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        if (bits_set == 0) {
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }

        /* Set the "not used" bit" for each key */
        bits_set = 0x80;

        err = otp_write(&otp->oem_programmed_flags.kcp_zero_bits,
                       sizeof(otp->oem_programmed_flags.kcp_zero_bits),
                       sizeof(bits_set), &bits_set, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = otp_write(&otp->oem_programmed_flags.kce_zero_bits,
                       sizeof(otp->oem_programmed_flags.kce_zero_bits),
                       sizeof(bits_set), &bits_set, NULL);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    } else {
        /* TODO transitions for the other LCSes */
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    printf("Provisioning for LCS \"%s\" completed, power-cycle board to continue\r\n",
           lcs == TFM_SLC_ASSEMBLY_AND_TEST ?
           "Assembly and Test" : "PSA ROT Provisioning" );
    while(1) {}
}

enum tfm_plat_err_t tfm_plat_otp_write(tfm_otp_element_id_t id,
                                       size_t in_len, const uint8_t *in)
{
    switch (id) {
        case PLAT_OTP_ID_HUK:
            return otp_write(otp->huk, sizeof(otp->huk), in_len, in,
                             (uint8_t*)&otp->icv_programmed_flags.huk_zero_bits);
        case PLAT_OTP_ID_IAK:
            return otp_write(otp->rot_public_key, sizeof(otp->rot_public_key),
                             in_len, in,
                             (uint8_t*)&otp->oem_programmed_flags.hbk1_zero_bits);

        case PLAT_OTP_ID_BOOT_SEED:
            return otp_write(otp->boot_seed, sizeof(otp->boot_seed),
                             in_len, in, (uint8_t*)&otp->boot_seed_bits_set);
        case PLAT_OTP_ID_LCS:
            return otp_write_lcs(in_len, in);
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            return otp_write(otp->implementation_id,
                             sizeof(otp->implementation_id), in_len, in,
                             (uint8_t*)&otp->implementation_id_bits_set);
        case PLAT_OTP_ID_HW_VERSION:
            return otp_write(otp->hw_version, sizeof(otp->hw_version), in_len,
                             in, (uint8_t*)&otp->hw_version_bits_set);
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            return otp_write(otp->verification_service_url,
                             sizeof(otp->verification_service_url), in_len, in,
                             (uint8_t*)&otp->verification_service_url_bits_set);
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            return otp_write(otp->profile_definition,
                             sizeof(otp->profile_definition), in_len,
                             in, (uint8_t*)&otp->profile_definition_bits_set);

        case PLAT_OTP_ID_IAK_LEN:
            return otp_write(otp->iak_len,
                             sizeof(otp->iak_len), in_len,
                             in, (uint8_t*)&otp->iak_len_bits_set);
        case PLAT_OTP_ID_IAK_TYPE:
            return otp_write(otp->iak_type,
                             sizeof(otp->iak_type), in_len,
                             in, (uint8_t*)&otp->iak_type_bits_set);
        case PLAT_OTP_ID_IAK_ID:
            return otp_write(otp->iak_id,
                             sizeof(otp->iak_id), in_len,
                             in, (uint8_t*)&otp->iak_id_bits_set);

        case PLAT_OTP_ID_BL2_ROTPK_0:
            return otp_write(otp->bl2_rotpk[0], sizeof(otp->bl2_rotpk[0]), in_len,
                             in, (uint8_t*)&otp->bl2_rotpk_bits_set[0]);
        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            return otp_write(otp->bl2_nv_counter[0],
                             sizeof(otp->bl2_nv_counter[0]), in_len, in, NULL);
#if MCUBOOT_IMAGE_NUMBER >= 2
        case PLAT_OTP_ID_BL2_ROTPK_1:
            return otp_write(otp->bl2_rotpk[1], sizeof(otp->bl2_rotpk[1]), in_len,
                             in, (uint8_t*)&otp->bl2_rotpk_bits_set[1]);
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            return otp_write(otp->bl2_nv_counter[1],
                             sizeof(otp->bl2_nv_counter[1]), in_len, in, NULL);
#endif /* MCUBOOT_IMAGE_NUMBER >= 2 */

#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            return otp_write(otp->bl2_rotpk[2], sizeof(otp->bl2_rotpk[2]), in_len,
                             in, (uint8_t*)&otp->bl2_rotpk_bits_set[2]);
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            return otp_write(otp->bl2_nv_counter[2],
                             sizeof(otp->bl2_nv_counter[2]), in_len, in, NULL);
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            return otp_write(otp->bl2_rotpk[3], sizeof(otp->bl2_rotpk[3]), in_len,
                             in, (uint8_t*)&otp->bl2_rotpk_bits_set[3]);
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            return otp_write(otp->bl2_nv_counter[3],
                             sizeof(otp->bl2_nv_counter[3]), in_len, in, NULL);
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            return TFM_PLAT_ERR_UNSUPPORTED;

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }
}


enum tfm_plat_err_t tfm_plat_otp_get_size(tfm_otp_element_id_t id,
                                          size_t *size)
{
    switch (id) {
        case PLAT_OTP_ID_HUK:
            *size = sizeof(otp->huk);
            break;
        case PLAT_OTP_ID_IAK:
            *size = sizeof(otp->rot_public_key);
            break;

        case PLAT_OTP_ID_BOOT_SEED:
            *size = sizeof(otp->boot_seed);
            break;
        case PLAT_OTP_ID_LCS:
            *size = sizeof(uint32_t);
            break;
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            *size = sizeof(otp->implementation_id);
            break;
        case PLAT_OTP_ID_HW_VERSION:
            *size = sizeof(otp->hw_version);
            break;
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            *size = sizeof(otp->verification_service_url);
            break;
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            *size = sizeof(otp->profile_definition);
            break;

        case PLAT_OTP_ID_IAK_LEN:
            *size = sizeof(otp->iak_len);
            break;
        case PLAT_OTP_ID_IAK_TYPE:
            *size = sizeof(otp->iak_type);
            break;
        case PLAT_OTP_ID_IAK_ID:
            *size = sizeof(otp->iak_id);
            break;

        case PLAT_OTP_ID_BL2_ROTPK_0:
            *size = sizeof(otp->bl2_rotpk[0]);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            *size = sizeof(otp->bl2_nv_counter[0]);
            break;

#if MCUBOOT_IMAGE_NUMBER >= 2
        case PLAT_OTP_ID_BL2_ROTPK_1:
            *size = sizeof(otp->bl2_rotpk[1]);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            *size = sizeof(otp->bl2_nv_counter[1]);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 2 */

#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            *size = sizeof(otp->bl2_rotpk[2]);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            *size = sizeof(otp->bl2_nv_counter[2]);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            *size = sizeof(otp->bl2_rotpk[3]);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            *size = sizeof(otp->bl2_nv_counter[3]);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            return TFM_PLAT_ERR_UNSUPPORTED;

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return TFM_PLAT_ERR_SUCCESS;
}
