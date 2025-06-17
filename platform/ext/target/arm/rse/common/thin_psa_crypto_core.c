/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
/**
 * \note This source file is derivative work of psa_crypto.c from the Mbed TLS project
 */
#include <assert.h>
#include <string.h>
#include <stdbool.h>

/* This module includes the driver_wrappers which assumes that private access to the
 * fields of implementation structures is enabled through the following defined macro
 */
#define MBEDTLS_ALLOW_PRIVATE_ACCESS

#include "psa/crypto.h"
#include "psa_crypto_driver_wrappers.h"

/**
 * \brief This macro defines the lifetime associated to TF-M builtin keys as
 *        persistent and as an ad-hoc location associated to the TFM_BUILTIN_KEY_LOADER
 *        driver. To be handled by the tfm_builtin_ker_loader driver, the lifetime of
 *        the platform keys must be set equal to this particular lifetime value
 */
#define PSA_CRYPTO_OPAQUE_VENDOR_KEY_LIFETIME \
            PSA_KEY_LIFETIME_FROM_PERSISTENCE_AND_LOCATION(PSA_KEY_LIFETIME_PERSISTENT, \
                                                           PSA_CRYPTO_OPAQUE_VENDOR_KEY_LOCATION)

/* KMU key size is fixed to 256-bits */
#define FIXED_KEYSIZE   ((size_t) 32)

static inline void psa_set_vendor_key_id(psa_key_attributes_t *attributes,
                                        mbedtls_svc_key_id_t key_id,
                                        psa_algorithm_t alg)
{
    psa_key_type_t key_type;

    psa_set_key_lifetime(attributes, PSA_CRYPTO_OPAQUE_VENDOR_KEY_LIFETIME);
    psa_set_key_bits(attributes, FIXED_KEYSIZE);
    psa_set_key_id(attributes, key_id);

    switch (alg) {
    case PSA_ALG_CCM:
        key_type = PSA_KEY_TYPE_AES;
        break;
    }

    psa_set_key_type(attributes, key_type);
}

/* Set the key for a multipart authenticated encryption operation. */
psa_status_t psa_aead_encrypt_setup(psa_aead_operation_t *operation,
                                    mbedtls_svc_key_id_t key_id,
                                    psa_algorithm_t alg)
{
    psa_key_attributes_t attributes = {0};

    psa_set_vendor_key_id(&attributes, key_id, alg);

    return psa_driver_wrapper_aead_encrypt_setup(operation,
                                                    &attributes,
                                                    NULL,
                                                    FIXED_KEYSIZE,
                                                    alg);
}
