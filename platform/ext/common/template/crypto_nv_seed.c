/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include "mbedtls/entropy.h"
#include "psa/internal_trusted_storage.h"

#if defined(MBEDTLS_ENTROPY_NV_SEED) && defined(MBEDTLS_PLATFORM_NV_SEED_ALT)

#define NV_SEED_FILE_ID 9

static unsigned char seed_value[MBEDTLS_ENTROPY_BLOCK_SIZE] = {
            0x12, 0x13, 0x23, 0x34, 0x0a, 0x05, 0x89, 0x78,
            0xa3, 0x66, 0x8c, 0x0d, 0x97, 0x55, 0x53, 0xca,
            0xb5, 0x76, 0x18, 0x62, 0x29, 0xc6, 0xb6, 0x79,
            0x75, 0xc8, 0x5a, 0x8d, 0x9e, 0x11, 0x8f, 0x85,
            0xde, 0xc4, 0x5f, 0x66, 0x21, 0x52, 0xf9, 0x39,
            0xd9, 0x77, 0x93, 0x28, 0xb0, 0x5e, 0x02, 0xfa,
            0x58, 0xb4, 0x16, 0xc8, 0x0f, 0x38, 0x91, 0xbb,
            0x28, 0x17, 0xcd, 0x8a, 0xc9, 0x53, 0x72, 0x66,
};

int tfm_plat_crypto_nv_seed_read(unsigned char *buf, size_t buf_len )
{
    psa_storage_uid_t uid = NV_SEED_FILE_ID;
    psa_status_t status;
    size_t data_length = 0;

    status = psa_its_get(uid, 0, buf_len, buf, &data_length);
    if(data_length != buf_len) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }
    return (int)status;
}

int tfm_plat_crypto_nv_seed_write(unsigned char *buf, size_t buf_len )
{
    psa_storage_uid_t uid = NV_SEED_FILE_ID;
    psa_status_t status;

    status = psa_its_set(uid, buf_len, buf, 0);
    return (int)status;
}

psa_status_t tfm_plat_crypto_create_entropy_seed_file(void)
{
    psa_status_t status = PSA_SUCCESS;

    status = tfm_plat_crypto_nv_seed_read(seed_value,
                                          MBEDTLS_ENTROPY_BLOCK_SIZE);
    if (status != PSA_SUCCESS) {
        status = tfm_plat_crypto_nv_seed_write(seed_value,
                                               MBEDTLS_ENTROPY_BLOCK_SIZE);
        if (status != PSA_SUCCESS) {
            return PSA_ERROR_GENERIC_ERROR;
        }
    }

    return status;
}
#endif
