/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "otp.h"
#include "boot_hal.h"
#ifdef TFM_MEASURED_BOOT_API
#include "boot_measurement.h"
#endif /* TFM_MEASURED_BOOT_API */
#include "uart_stdout.h"
#include "fih.h"
#include "util.h"
#include "tfm_log.h"
#include "image.h"
#include "region_defs.h"
#include "tfm_plat_nv_counters.h"
#include "tfm_plat_otp.h"
#include "psa/crypto.h"

#include "psa/crypto.h"
#include "mbedtls/lms.h"
#include "tfm_builtin_key_ids.h"

#include <assert.h>
#include <string.h>

#ifndef TFM_BL1_MEMORY_MAPPED_FLASH
#include "Driver_Flash.h"
#endif /* !TFM_BL1_MEMORY_MAPPED_FLASH */

#ifndef TFM_BL1_MEMORY_MAPPED_FLASH
extern ARM_DRIVER_FLASH FLASH_DEV_NAME_BL1;
#endif /* !TFM_BL1_MEMORY_MAPPED_FLASH */

#if defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION)
#include "bl1_2_suites.h"
#endif /* defined(TEST_BL1_1) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION) */


/* Disable both semihosting code and argv usage for main */
#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
__asm("  .global __ARM_use_no_argv\n");
#endif

static psa_status_t store_boot_measurement(const struct bl1_2_image_t *image,
                                           uint8_t *rotpk_hash, size_t rotpk_hash_size,
                                           uint8_t *image_hash, size_t image_hash_len)
{
    struct boot_measurement_metadata bl2_metadata = {
        .measurement_type = BL2_HASH_ALG,
        .sw_type = "BL2",
        .sw_version = {
            image->protected_values.version.major,
            image->protected_values.version.minor,
            image->protected_values.version.revision,
            image->protected_values.version.build_num,
        },
    };

    if (rotpk_hash_size > sizeof(bl2_metadata.signer_id)) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    memcpy(bl2_metadata.signer_id, rotpk_hash, rotpk_hash_size);
    bl2_metadata.signer_id_size = rotpk_hash_size;

    /* Save the boot measurement of the BL2 image. */
    return boot_store_measurement(BOOT_MEASUREMENT_SLOT_BL2, image_hash,
                                  image_hash_len, &bl2_metadata, true);
}
#endif /* TFM_MEASURED_BOOT_API */

static fih_int is_image_security_counter_valid(struct bl1_2_image_t *img)
{
    uint32_t security_counter;
    fih_int fih_rc;
    enum tfm_plat_err_t plat_err;

    plat_err = tfm_plat_read_nv_counter(PLAT_NV_COUNTER_BL1_0,
                                        sizeof(security_counter),
                                        (uint8_t *)&security_counter);
    fih_rc = fih_int_encode_zero_equality(plat_err);
    if (fih_not_eq(fih_rc, FIH_SUCCESS)) {
        FIH_RET(fih_rc);
    }

    /* Encodes 0 to true and 1 to false, so the actual comparison is flipped */
    FIH_RET(
        fih_int_encode_zero_equality(security_counter
                                     > img->protected_values.security_counter));
}

#define BL1_2_CONFIG_HASH_ALG PSA_ALG_SHA_384
#define BL1_2_CONFIG_ROTPK_HASH_ALG PSA_ALG_SHA_384

psa_status_t is_image_signature_valid(struct bl1_2_image_t *img)
{
    fih_int fih_rc = FIH_FAILURE;
    uint8_t image_hash[PSA_HASH_LENGTH(BL1_2_CONFIG_HASH_ALG)];
    size_t image_hash_size;
    psa_key_attributes_t attr;
    psa_algorithm_t alg;
    psa_status_t status;
    psa_key_id_t rotpk;
    uint8_t rotpk_hash[PSA_HASH_LENGTH(BL1_2_CONFIG_ROTPK_HASH_ALG)][BL1_CONFIG_BL1_2_MAX_SIGNERS];
#ifndef BL1_CONFIG_BL1_2_EMBED_ROTPK_IN_IMAGE
    uint8_t rotpk_data[BL1_ROTPK_MAX_SIZE];
    size_t rotpk_data_size;
#endif
    struct boot_measurement_metadata metadata;

    enum tfm_key_id_builtin_t rotpk_ids[BL1_CONFIG_BL1_2_MAX_SIGNERS] = {
        TFM_BUILTIN_KEY_ID_BL1_ROTPK_0,
        TFM_BUILTIN_KEY_ID_BL1_ROTPK_1,
    };

    status = psa_hash_compute(BL1_2_CONFIG_HASH_ALG,
                              (uint8_t *)&img->protected_values, sizeof(img->protected_values),
                              image_hash, sizeof(image_hash), &image_hash_size);
    if (status != PSA_SUCCESS) {
        return status;
    }

    for (uint32_t idx = 0; idx < BL1_CONFIG_BL1_2_MAX_SIGNERS; idx++) {
        rotpk = rotpk_ids[idx];
    #ifdef BL1_CONFIG_BL1_2_EMBED_ROTPK_IN_IMAGE
        /* This is actually the public key hash */
        status = psa_export_public_key(rotpk, rotpk_hash[idx], sizeof(rotpk_hash[idx]), NULL);
        if (status != PSA_SUCCESS) {
            return status;
        }

        status = psa_hash_compare(BL1_CONFIG_HASH_ALG, img->header.signers[idx].rotpk,
                                  sizeof(img->header.signers[idx].rotpk_len), rotpk_hash[idx], sizof(rotpk_hash[idx]));
        if (status != PSA_SUCCESS) {
            return status;
        }

        status = psa_get_key_attributes(TFM_BL1_KEY_ROTPK_0, &attr);
        if (status != PSA_SUCCESS) {
            return status;
        }

        status = psa_import_key(&attr, img->header.signers[idx].rotpk,
                                img->header.signers[idx].rotpk_len, &rotpk);
        if (status != PSA_SUCCESS) {
            return status;
        }
    #else
        /* This is the whole public key */
        status = psa_export_public_key(rotpk, rotpk_data, sizeof(rotpk_data), &rotpk_data_size);
        if (status != PSA_SUCCESS) {
            return status;
        }

        status = psa_hash_compute(BL1_CONFIG_ROTPK_HASH_ALG,
                                  rotpk_data, rotpk_data_size,
                                  rotpk_hash[idx], sizeof(rotpk_hash), NULL);
        if (status != PSA_SUCCESS) {
            return status;
        }
    #endif

        psa_get_key_attributes(rotpk_ids[idx], &attr);
        alg = psa_get_key_algorithm(&attr);

        if (PSA_ALG_IS_LMS(alg)) {
            status = psa_verify_message(rotpk, alg,
                                        (uint8_t *)&img->protected_values, sizeof(img->protected_values),
                                        img->header.sig, sizeof(img->header.sig));
            if (status != PSA_SUCCESS) {
                return status;
            }
        } else {
            status = psa_verify_hash(rotpk, alg,
                                     image_hash, image_hash_size,
                                     img->header.sig, sizeof(img->header.sig));
            if (status != PSA_SUCCESS) {
                return status;
            }
        }

    #ifdef BL1_CONFIG_BL1_2_EMBED_ROTPK_IN_IMAGE
        status = psa_destroy_key(rotpk);
        if (status != PSA_SUCCESS) {
            return status;
        }
    #endif
    }

    /* Hash all of the ROTPK hashes so that the measurement is of fixed size */
    status = psa_hash_compute(BL1_2_CONFIG_ROTPK_HASH_ALG, (uint8_t *)rotpk_hash, sizeof(rotpk_hash),
                              (uint8_t *)rotpk_hash, sizeof(rotpk_hash[0]), NULL);
    if (status != PSA_SUCCESS) {
        return status;
    }

    status = store_boot_measurement(img, rotpk_hash[0], sizeof(rotpk_hash[0]),
                                    image_hash, image_hash_size);
    if (status != PSA_SUCCESS) {
        return status;
    }

    return PSA_SUCCESS;
}

#ifndef TEST_BL1_2
static
#endif
fih_int bl1_2_validate_image_at_addr(struct bl1_2_image_t *image)
{
    fih_int fih_rc = FIH_FAILURE;

    FIH_CALL(is_image_security_counter_valid, fih_rc, image);
    if (fih_not_eq(fih_rc, FIH_SUCCESS)) {
        ERROR("BL2 image security_counter failed to validate\n");
        FIH_RET(fih_rc);
    }

    FIH_CALL(is_image_signature_valid, fih_rc, image);
    if (fih_not_eq(fih_rc, FIH_SUCCESS)) {
        ERROR("BL2 image signature failed to validate\n");
        FIH_RET(fih_rc);
    }

    FIH_RET(FIH_SUCCESS);
}

#ifndef TEST_BL1_2
static
#endif
psa_status_t copy_and_decrypt_image(uint32_t image_id, struct bl1_2_image_t *image)
{
    psa_status_t status;
    int rc;
    struct bl1_2_image_t *image_to_decrypt;

#ifdef TFM_BL1_MEMORY_MAPPED_FLASH
    /* If we have memory-mapped flash, we can do the decrypt directly from the
     * flash and output to the SRAM. This is significantly faster if the AES
     * invocation calls through to a crypto accelerator with a DMA, and slightly
     * faster otherwise.
     */
    image_to_decrypt = (struct bl1_2_image_t *)(FLASH_BL1_BASE_ADDRESS +
                       bl1_image_get_flash_offset(image_id));

    /* Copy everything that isn't encrypted, to prevent TOCTOU attacks and
     * simplify logic.
     */
    memcpy(image, image_to_decrypt, sizeof(struct bl1_2_image_t) -
           sizeof(image->protected_values.encrypted_data));
#else
    /* If the flash isn't memory-mapped, defer to the flash driver to copy the
     * entire block in to SRAM. We'll then do the decrypt in-place.
     */
    flash_offset = bl1_image_get_flash_offset(image_id);
    rc = FLASH_DEV_NAME_BL1.ReadData(flash_offset, out, sizeof(struct bl1_2_image_t));

    image_to_decrypt = (struct bl1_2_image_t *)BL2_IMAGE_START;
#endif /* TFM_BL1_MEMORY_MAPPED_FLASH */

    /* As the security counter is an attacker controlled parameter, bound the
     * values to a sensible range. In this case, we choose 1024 as the bound as
     * it is the same as the max amount of signatures as a H=10 LMS key.
     */
    if (image->protected_values.security_counter >= 1024) {
        FIH_RET(FIH_FAILURE);
    }

    /* The image security counter is used as a KDF input */
    rc = bl1_derive_key(TFM_BL1_KEY_BL2_ENCRYPTION, label, sizeof(label),
                        (uint8_t *)&image->protected_values.security_counter,
                        sizeof(image->protected_values.security_counter),
                        key_buf, sizeof(key_buf));
    if (rc) {
        FIH_RET(fih_int_encode_zero_equality(rc));
    }

    rc = bl1_aes_256_ctr_decrypt(TFM_BL1_KEY_USER, key_buf,
                                 image->header.ctr_iv,
                                 (uint8_t *)&image_to_decrypt->protected_values.encrypted_data,
                                 sizeof(image->protected_values.encrypted_data),
                                 (uint8_t *)&image->protected_values.encrypted_data);
    if (rc) {
        FIH_RET(fih_int_encode_zero_equality(rc));
    }

    if (image->protected_values.encrypted_data.decrypt_magic
            != BL1_2_IMAGE_DECRYPT_MAGIC_EXPECTED) {
        FIH_RET(FIH_FAILURE);
    }

    FIH_RET(FIH_SUCCESS);
}

static psa_status_t bl1_2_validate_image(uint32_t image_id)
{
    psa_status_t status;
    struct bl1_2_image_t *image = (struct bl1_2_image_t *)BL2_IMAGE_START;

    status = copy_and_decrypt_image(image_id, image);
    if (status != PSA_SUCCESS) {
        ERROR("BL2 image failed to decrypt\n");
        return status;
    }

    INFO("BL2 image decrypted successfully\n");

    status = bl1_2_validate_image_at_addr(image);
    if (status != PSA_SUCCESS) {
        ERROR("BL2 image failed to validate\n");
        return status;
    }

    INFO("BL2 image validated successfully\n");

    return PSA_SUCCESS;
}

int main(void)
{
    psa_status_t status;
    psa_status_t recovery_status;

    status = boot_platform_init();
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    INFO("starting TF-M bl1_2\n");

#if defined(TEST_BL1_2) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION)
    run_bl1_2_testsuite();
#endif /* defined(TEST_BL1_2) && defined(PLATFORM_DEFAULT_BL1_TEST_EXECUTION) */

    status = boot_platform_post_init();
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    status = boot_platform_pre_load(0);
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    do {
        INFO("Attempting to boot image 0\n");
        status = bl1_2_validate_image(0);
        if (status != PSA_SUCCESS) {
            INFO("Attempting to boot image 1\n");
            status = bl1_2_validate_image(1);
        }

        if (status != PSA_SUCCESS) {
            recovery_status = boot_initiate_recovery_mode(0);
            if (recovery_status != PSA_SUCCESS) {
                boot_platform_error_state(status);
            }
        }
    } while (status != PSA_SUCCESS);

    status = boot_platform_post_load(0);
    if (status != PSA_SUCCESS) {
        boot_platform_error_state(status);
    }

    INFO("Jumping to BL2\n");
    boot_platform_start_next_image((struct boot_arm_vector_table *)BL2_CODE_START);

    /* This should never happen */
    boot_platform_error_state(0);
}
