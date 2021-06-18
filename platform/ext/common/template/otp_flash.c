/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* NOTE: For the security of the protected storage system, the bootloader
 * rollback protection, and the protection of cryptographic material  it is
 * CRITICAL to use a internal (in-die) persistent memory for the implementation
 * of the OTP_NV_COUNTERS flash area (see flash_otp_nv_layout.c).
 */

#include "tfm_plat_otp.h"

#include "flash_layout.h"
#include "flash_otp_nv_layout.h"

#include <string.h>

enum tfm_plat_err_t tfm_plat_otp_init(void)
{
    return init_otp_nv_counters_flash();
}

static enum tfm_plat_err_t write_output(enum tfm_otp_element_id_t id,
                                        uint8_t *value, size_t out_len,
                                        uint8_t *out)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    size_t value_size;
    size_t copy_size;

    err = tfm_plat_otp_get_size(id, &value_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    copy_size = out_len < value_size ? out_len : value_size;

    memcpy(out, value, copy_size);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t tfm_plat_otp_read(enum tfm_otp_element_id_t id,
                                      size_t out_len, uint8_t *out)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t values;

    err = read_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    switch (id) {
        case PLAT_OTP_ID_HUK:
            return write_output(id, values.flash_otp_layout.huk, out_len, out);
        case PLAT_OTP_ID_IAK:
            return write_output(id, values.flash_otp_layout.iak, out_len, out);
        case PLAT_OTP_ID_IAK_LEN:
            return write_output(id, values.flash_otp_layout.iak_len, out_len, out);
        case PLAT_OTP_ID_IAK_TYPE:
            return write_output(id, values.flash_otp_layout.iak_type, out_len, out);
        case PLAT_OTP_ID_IAK_ID:
            return write_output(id, values.flash_otp_layout.iak_id, out_len, out);

        case PLAT_OTP_ID_BOOT_SEED:
            return write_output(id, values.flash_otp_layout.boot_seed, out_len, out);
        case PLAT_OTP_ID_LCS:
            return write_output(id, values.flash_otp_layout.lcs, out_len, out);
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            return write_output(id, values.flash_otp_layout.implementation_id, out_len, out);
        case PLAT_OTP_ID_HW_VERSION:
            return write_output(id, values.flash_otp_layout.hw_version, out_len, out);
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            return write_output(id, values.flash_otp_layout.verification_service_url, out_len, out);
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            return write_output(id, values.flash_otp_layout.profile_definition, out_len, out);

        case PLAT_OTP_ID_BL2_ROTPK_0:
            return write_output(id, values.flash_otp_layout.bl2_rotpk_0, out_len, out);
        case PLAT_OTP_ID_BL2_ROTPK_1:
            return write_output(id, values.flash_otp_layout.bl2_rotpk_1, out_len, out);
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            return write_output(id, values.flash_otp_layout.bl2_rotpk_2, out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            return write_output(id, values.flash_otp_layout.bl2_rotpk_3, out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            return write_output(id, values.flash_otp_layout.bl2_nv_counter_0, out_len, out);
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            return write_output(id, values.flash_otp_layout.bl2_nv_counter_1, out_len, out);
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            return write_output(id, values.flash_otp_layout.bl2_nv_counter_2, out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            return write_output(id, values.flash_otp_layout.bl2_nv_counter_3, out_len, out);
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            return write_output(id, values.flash_otp_layout.entropy_seed, out_len, out);

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

static enum tfm_plat_err_t read_input(enum tfm_otp_element_id_t id,
                                      uint8_t *value, size_t in_len,
                                      const uint8_t *in)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    size_t value_size;
    size_t copy_size;

    err = tfm_plat_otp_get_size(id, &value_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    copy_size = in_len < value_size ? in_len : value_size;

    memcpy(value, in, copy_size);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t tfm_plat_otp_write(enum tfm_otp_element_id_t id,
                                       size_t in_len, const uint8_t *in)
{
    enum tfm_plat_err_t err = TFM_PLAT_ERR_SUCCESS;
    struct flash_otp_nv_counters_region_t values;

    err = read_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    switch (id) {
        case PLAT_OTP_ID_HUK:
            read_input(id, values.flash_otp_layout.huk, in_len, in);
            break;
        case PLAT_OTP_ID_IAK:
            read_input(id, values.flash_otp_layout.iak, in_len, in);
            break;
        case PLAT_OTP_ID_IAK_LEN:
            read_input(id, values.flash_otp_layout.iak_len, in_len, in);
            break;
        case PLAT_OTP_ID_IAK_TYPE:
            read_input(id, values.flash_otp_layout.iak_type, in_len, in);
            break;
        case PLAT_OTP_ID_IAK_ID:
            read_input(id, values.flash_otp_layout.iak_id, in_len, in);
            break;

        case PLAT_OTP_ID_BOOT_SEED:
            read_input(id, values.flash_otp_layout.boot_seed, in_len, in);
            break;
        case PLAT_OTP_ID_LCS:
            read_input(id, values.flash_otp_layout.lcs, in_len, in);
            break;
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            read_input(id, values.flash_otp_layout.implementation_id, in_len, in);
            break;
        case PLAT_OTP_ID_HW_VERSION:
            read_input(id, values.flash_otp_layout.hw_version, in_len, in);
            break;
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            read_input(id, values.flash_otp_layout.verification_service_url, in_len, in);
            break;
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            read_input(id, values.flash_otp_layout.profile_definition, in_len, in);
            break;

        case PLAT_OTP_ID_BL2_ROTPK_0:
            read_input(id, values.flash_otp_layout.bl2_rotpk_0, in_len, in);
            break;
        case PLAT_OTP_ID_BL2_ROTPK_1:
            read_input(id, values.flash_otp_layout.bl2_rotpk_1, in_len, in);
            break;
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            read_input(id, values.flash_otp_layout.bl2_rotpk_2, in_len, in);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            read_input(id, values.flash_otp_layout.bl2_rotpk_3, in_len, in);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            read_input(id, values.flash_otp_layout.bl2_nv_counter_0, in_len, in);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            read_input(id, values.flash_otp_layout.bl2_nv_counter_1, in_len, in);
            break;
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            read_input(id, values.flash_otp_layout.bl2_nv_counter_2, in_len, in);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            read_input(id, values.flash_otp_layout.bl2_nv_counter_3, in_len, in);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            read_input(id, values.flash_otp_layout.entropy_seed, in_len, in);
            break;

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }

    err = write_otp_nv_counters_flash(&values);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return err;
}

enum tfm_plat_err_t tfm_plat_otp_get_size(enum tfm_otp_element_id_t id,
                                          size_t *size)
{
    struct flash_otp_nv_counters_region_t values;

    switch (id) {
        case PLAT_OTP_ID_HUK:
            *size = sizeof(values.flash_otp_layout.huk);
            break;
        case PLAT_OTP_ID_IAK:
            *size = sizeof(values.flash_otp_layout.iak);
            break;
        case PLAT_OTP_ID_IAK_LEN:
            *size = sizeof(values.flash_otp_layout.iak_len);
            break;
        case PLAT_OTP_ID_IAK_TYPE:
            *size = sizeof(values.flash_otp_layout.iak_type);
            break;
        case PLAT_OTP_ID_IAK_ID:
            *size = sizeof(values.flash_otp_layout.iak_id);
            break;

        case PLAT_OTP_ID_BOOT_SEED:
            *size = sizeof(values.flash_otp_layout.boot_seed);
            break;
        case PLAT_OTP_ID_LCS:
            *size = sizeof(values.flash_otp_layout.lcs);
            break;
        case PLAT_OTP_ID_IMPLEMENTATION_ID:
            *size = sizeof(values.flash_otp_layout.implementation_id);
            break;
        case PLAT_OTP_ID_HW_VERSION:
            *size = sizeof(values.flash_otp_layout.hw_version);
            break;
        case PLAT_OTP_ID_VERIFICATION_SERVICE_URL:
            *size = sizeof(values.flash_otp_layout.verification_service_url);
            break;
        case PLAT_OTP_ID_PROFILE_DEFINITION:
            *size = sizeof(values.flash_otp_layout.profile_definition);
            break;

        case PLAT_OTP_ID_BL2_ROTPK_0:
            *size = sizeof(values.flash_otp_layout.bl2_rotpk_0);
            break;
        case PLAT_OTP_ID_BL2_ROTPK_1:
            *size = sizeof(values.flash_otp_layout.bl2_rotpk_1);
            break;
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_BL2_ROTPK_2:
            *size = sizeof(values.flash_otp_layout.bl2_rotpk_2);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_BL2_ROTPK_3:
            *size = sizeof(values.flash_otp_layout.bl2_rotpk_3);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_NV_COUNTER_BL2_0:
            *size = sizeof(values.flash_otp_layout.bl2_nv_counter_0);
            break;
        case PLAT_OTP_ID_NV_COUNTER_BL2_1:
            *size = sizeof(values.flash_otp_layout.bl2_nv_counter_1);
            break;
#if MCUBOOT_IMAGE_NUMBER >= 3
        case PLAT_OTP_ID_NV_COUNTER_BL2_2:
            *size = sizeof(values.flash_otp_layout.bl2_nv_counter_2);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 3 */
#if MCUBOOT_IMAGE_NUMBER >= 4
        case PLAT_OTP_ID_NV_COUNTER_BL2_3:
            *size = sizeof(values.flash_otp_layout.bl2_nv_counter_3);
            break;
#endif /* MCUBOOT_IMAGE_NUMBER >= 4 */

        case PLAT_OTP_ID_ENTROPY_SEED:
            *size = sizeof(values.flash_otp_layout.entropy_seed);
            break;

        default:
            return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return TFM_PLAT_ERR_SUCCESS;
}
