/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_builtin_keys.h"
#include "kmu_drv.h"
#include "mbedtls/private_access.h"

extern struct kmu_dev_t KMU_DEV_S;

const struct kmu_key_export_config_t aes_key0_export_config_128 = {
    .export_address = CC3XX_BASE_S + 0x400,                                     /* CC3XX AES_KEY_0 register */
    .destination_port_write_delay = 0,                                          /* No delay */
    .destination_port_address_increment = 0x01,                                 /* Increment by 4 bytes with each write */
    .destination_port_data_width_code = KMU_DESTINATION_PORT_WIDTH_32_BITS,     /* Write 32 bits with each write */
    .destination_port_data_writes_code = KMU_DESTINATION_PORT_WIDTH_4_WRITES,   /* Perform 4 writes (total 128 bits) */
    .new_mask_for_next_key_writes = true,                                       /* refresh the masking */
    .write_mask_disable = false,                                                /* Don't disable the masking */
};

const struct kmu_key_export_config_t aes_key0_export_config_256 = {
    .export_address = CC3XX_BASE_S + 0x400,                                     /* CC3XX AES_KEY_0 register */
    .destination_port_write_delay = 0,                                          /* No delay */
    .destination_port_address_increment = 0x01,                                 /* Increment by 4 bytes with each write */
    .destination_port_data_width_code = KMU_DESTINATION_PORT_WIDTH_32_BITS,     /* Write 32 bits with each write */
    .destination_port_data_writes_code = KMU_DESTINATION_PORT_WIDTH_8_WRITES,   /* Perform 8 writes (total 256 bits) */
    .new_mask_for_next_key_writes = true,                                       /* refresh the masking */
    .write_mask_disable = false,                                                /* Don't disable the masking */
};

const struct kmu_key_export_config_t aes_key1_export_config_128 = {
    .export_address = CC3XX_BASE_S + 0x420,                                     /* CC3XX AES_KEY_1 register */
    .destination_port_write_delay = 0,                                          /* No delay */
    .destination_port_address_increment = 0x01,                                 /* Increment by 4 bytes with each write */
    .destination_port_data_width_code = KMU_DESTINATION_PORT_WIDTH_32_BITS,     /* Write 32 bits with each write */
    .destination_port_data_writes_code = KMU_DESTINATION_PORT_WIDTH_4_WRITES,   /* Perform 4 writes (total 128 bits) */
    .new_mask_for_next_key_writes = true,                                       /* refresh the masking */
    .write_mask_disable = false,                                                /* Don't disable the masking */
};

const struct kmu_key_export_config_t aes_key1_export_config_256 = {
    .export_address = CC3XX_BASE_S + 0x420,                                     /* CC3XX AES_KEY_1 register */
    .destination_port_write_delay = 0,                                          /* No delay */
    .destination_port_address_increment = 0x01,                                 /* Increment by 4 bytes with each write */
    .destination_port_data_width_code = KMU_DESTINATION_PORT_WIDTH_32_BITS,     /* Write 32 bits with each write */
    .destination_port_data_writes_code = KMU_DESTINATION_PORT_WIDTH_8_WRITES,   /* Perform 8 writes (total 256 bits) */
    .new_mask_for_next_key_writes = true,                                       /* refresh the masking */
    .write_mask_disable = false,                                                /* Don't disable the masking */
};

static const struct cc3xx_builtin_key_store cc3xx_key_arguments[CC3XX_BUILTIN_KEY_SLOT_COUNT] = {0};

psa_status_t cc3xx_get_key_buffer_size(mbedtls_svc_key_id_t key_id, size_t *len)
{
    *len = sizeof(uint32_t);
    return PSA_SUCCESS;
}

psa_status_t cc3xx_get_builtin_key(
        psa_drv_slot_number_t slot_number, psa_key_attributes_t *attributes,
        uint8_t *key_buffer, size_t key_buffer_size, size_t *key_buffer_length)
{
    struct cc3xx_builtin_key_store *key_args_internal;

    if (attributes == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (key_buffer == NULL) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    if (slot_number < CC3XX_BUILTIN_KEY_SLOT_MIN || slot_number >= CC3XX_BUILTIN_KEY_SLOT_MAX) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    key_args_internal = &cc3xx_key_arguments[CC3XX_BUILTIN_KEY_SLOT_INDEX(slot_number)];

    ((uint32_t *)key_buffer)[0] = slot_number;
    *key_buffer_length = sizeof(uint32_t);

    // Only AES is supported by the opaque driver yet.
    attributes->MBEDTLS_PRIVATE(type) = PSA_KEY_TYPE_AES;
    attributes->MBEDTLS_PRIVATE(policy).MBEDTLS_PRIVATE(usage) = CC3XX_KEY_USAGE;
    attributes->MBEDTLS_PRIVATE(policy).MBEDTLS_PRIVATE(alg) = key_args_internal->algorithm;
    attributes->MBEDTLS_PRIVATE(policy).MBEDTLS_PRIVATE(alg2) = key_args_internal->algorithm2;
    attributes->MBEDTLS_PRIVATE(bits) = key_args_internal->key_bit_size;

    return PSA_SUCCESS;
}

psa_status_t cc3xx_set_builtin_key(psa_drv_slot_number_t slot_number, psa_algorithm_t alg, psa_algorithm_t alg2,
                                   uint8_t *key_buffer, size_t key_buffer_size)
{
    struct kmu_key_export_config_t *aes_key_config_ptr = NULL;
    struct cc3xx_builtin_key_store *key_args_internal;
    const psa_drv_slot_number_t slot_number_ccm = slot_number + 1;
    uint32_t kmu_slot_id = slot_number;
    enum kmu_error_t err;

    if (key_buffer == NULL) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    if (slot_number < CC3XX_BUILTIN_KEY_SLOT_MIN || slot_number >= CC3XX_BUILTIN_KEY_SLOT_MAX) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    key_args_internal = &cc3xx_key_arguments[CC3XX_BUILTIN_KEY_SLOT_INDEX(slot_number)];
    key_args_internal->slot_number = slot_number;
    key_args_internal->key_id = CC3XX_BUILTIN_KEY_ID_PROM_SLOT(slot_number);
    key_args_internal->algorithm = alg;
    key_args_internal->algorithm2 = alg2;

    if (BUILTIN_KEY_BIT_SIZE_128 == key_buffer_size) {
        key_args_internal->key_bit_size = BYTE_TO_BITS(BUILTIN_KEY_BIT_SIZE_128);
        aes_key_config_ptr = &aes_key0_export_config_128;
    }
    else if (BUILTIN_KEY_BIT_SIZE_256 == key_buffer_size) {
        key_args_internal->key_bit_size = BYTE_TO_BITS(BUILTIN_KEY_BIT_SIZE_256);
        aes_key_config_ptr = &aes_key0_export_config_256;
    }
    else {
        return PSA_ERROR_NOT_PERMITTED;
    }

    err = kmu_set_key(&KMU_DEV_S, slot_number, key_buffer, key_buffer_size);
    if (KMU_ERROR_NONE != err) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }
    err = kmu_set_key_locked(&KMU_DEV_S, slot_number);
    if (KMU_ERROR_NONE != err) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }
    err = kmu_set_key_export_config(&KMU_DEV_S, slot_number, aes_key_config_ptr);
    if (KMU_ERROR_NONE != err) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }
    err = kmu_set_key_export_config_locked(&KMU_DEV_S, slot_number);
    if (KMU_ERROR_NONE != err) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    if (PSA_ALG_CCM == alg || PSA_ALG_CCM == alg2) {
        key_args_internal = &cc3xx_key_arguments[CC3XX_BUILTIN_KEY_SLOT_INDEX(slot_number_ccm)];
        key_args_internal->slot_number = slot_number_ccm;
        key_args_internal->key_id = CC3XX_BUILTIN_KEY_ID_PROM_SLOT(slot_number_ccm);
        key_args_internal->algorithm = alg;
        key_args_internal->algorithm2 = alg2;

        if (BUILTIN_KEY_BIT_SIZE_128 == key_buffer_size) {
            key_args_internal->key_bit_size = BYTE_TO_BITS(BUILTIN_KEY_BIT_SIZE_128);
            aes_key_config_ptr = &aes_key1_export_config_128;
        }
        else if (BUILTIN_KEY_BIT_SIZE_256 == key_buffer_size) {
            key_args_internal->key_bit_size = BYTE_TO_BITS(BUILTIN_KEY_BIT_SIZE_256);
            aes_key_config_ptr = &aes_key1_export_config_256;
        }

        err = kmu_set_key(&KMU_DEV_S, slot_number_ccm, key_buffer, key_buffer_size);
        if (KMU_ERROR_NONE != err) {
            return PSA_ERROR_HARDWARE_FAILURE;
        }
        err = kmu_set_key_locked(&KMU_DEV_S, slot_number_ccm);
        if (KMU_ERROR_NONE != err) {
            return PSA_ERROR_HARDWARE_FAILURE;
        }
        err = kmu_set_key_export_config(&KMU_DEV_S, slot_number_ccm, aes_key_config_ptr);
        if (KMU_ERROR_NONE != err) {
            return PSA_ERROR_HARDWARE_FAILURE;
        }
        err = kmu_set_key_export_config_locked(&KMU_DEV_S, slot_number_ccm);
        if (KMU_ERROR_NONE != err) {
            return PSA_ERROR_HARDWARE_FAILURE;
        }
    }

    return PSA_SUCCESS;
}
