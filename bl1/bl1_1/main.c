/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_plat_provisioning.h"
#include "tfm_plat_otp.h"
#include "boot_hal.h"
#include "psa/crypto.h"
#include "region_defs.h"
#include "tfm_log.h"

#ifdef TFM_MEASURED_BOOT_API
#include "boot_measurement.h"
#endif /* TFM_MEASURED_BOOT_API */

#include <string.h>

#if defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION)
#include "bl1_1_suites.h"
#endif /* defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION) */

/* Disable both semihosting code and argv usage for main */
#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
__asm("  .global __ARM_use_no_argv\n");
#endif

#define BL1_2_HASH_SIZE (PSA_HASH_SIZE(BL1_1_CONFIG_HASH_ALG))

uint8_t computed_bl1_2_hash[BL1_2_HASH_SIZE];

#ifdef TFM_MEASURED_BOOT_API
static void collect_boot_measurement(void)
{
    struct boot_measurement_metadata bl1_2_metadata = {
        .measurement_type = BL1_1_CONFIG_HASH_ALG,
        .signer_id = { 0 },
        .signer_id_size = 0,
        .sw_type = "BL1_2",
        .sw_version = { 0 },
    };

    /* Missing metadata:
     * - image version: not available,
     * - signer ID: the BL1_2 image is not signed.
     */
    if (boot_store_measurement(BOOT_MEASUREMENT_SLOT_BL1_2, computed_bl1_2_hash,
                               BL1_2_HASH_SIZE, &bl1_2_metadata, true)) {
        WARN("Failed to store boot measurement of BL1_2\n");
    }
}
#endif /* TFM_MEASURED_BOOT_API */

#ifndef TEST_BL1_1
static
#endif
psa_status_t bl1_1_validate_image_at_addr(const uint8_t *image, size_t image_len)
{
    enum tfm_plat_err_t plat_err;
    psa_status_t status;
    uint8_t stored_bl1_2_hash[PSA_HASH_LENGTH(BL1_1_CONFIG_HASH_ALG)];
    size_t computed_hash_len;

    status = psa_hash_compute(BL1_1_CONFIG_HASH_ALG,
                              image, image_len,
                              computed_bl1_2_hash, sizeof(computed_bl1_2_hash),
                              &computed_hash_len);
    if (status != PSA_SUCCESS) {
        return status;
    }

    plat_err = tfm_plat_otp_read(PLAT_OTP_ID_BL1_2_IMAGE_HASH, BL1_2_HASH_SIZE,
                                 stored_bl1_2_hash);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return (psa_status_t)plat_err;
    }

    if (memcmp(stored_bl1_2_hash, computed_bl1_2_hash, computed_hash_len) == 0) {
        return PSA_SUCCESS;
    } else {
        return PSA_ERROR_INVALID_SIGNATURE;
    }
}

int main(void)
{
    size_t bl1_2_image_size;
    psa_status_t status;
    psa_status_t recovery_status;

    status = boot_platform_init();
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    INFO("Starting TF-M BL1_1\n");

#if defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION)
    run_bl1_1_testsuite();
#endif /* defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION) */

    if (tfm_plat_provisioning_is_required()) {
        status = tfm_plat_provisioning_perform();
        if (status != PSA_SUCCESS) {
            ERROR("BL1 provisioning failed\n");
            boot_platform_error_state(status);
        }
    }

    tfm_plat_provisioning_check_for_dummy_keys();

    status = boot_platform_post_init();
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    status = boot_platform_pre_load(0);
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    do {
        status = tfm_plat_otp_read(PLAT_OTP_ID_BL1_2_IMAGE_LEN,
                                   sizeof(bl1_2_image_size),
                                   (uint8_t *)&bl1_2_image_size);
        if (status != PSA_SUCCESS) {
            boot_platform_error_state(status);
        }

        status = tfm_plat_otp_read(PLAT_OTP_ID_BL1_2_IMAGE, bl1_2_image_size, (uint8_t *)BL1_2_CODE_START);
        if (status != PSA_SUCCESS) {
            boot_platform_error_state(status);
        }

        status = bl1_1_validate_image_at_addr((uint8_t *)BL1_2_CODE_START,
                                              bl1_2_image_size);

        if (status != PSA_SUCCESS) {
            ERROR("BL1_2 image failed to validate\n");

            recovery_status = boot_initiate_recovery_mode(0);
            if (recovery_status != PSA_SUCCESS) {
                boot_platform_error_state(recovery_status);
            }
        }
    } while (status != PSA_SUCCESS);

    status = boot_platform_post_load(0);
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

#ifdef TFM_MEASURED_BOOT_API
    collect_boot_measurement();
#endif /* TFM_MEASURED_BOOT_API */

    INFO("Jumping to BL1_2\n");
    /* Jump to BL1_2 */
    boot_platform_start_next_image((struct boot_arm_vector_table *)BL1_2_CODE_START);

    /* This should never happen */
    boot_platform_error_state(0);
}
