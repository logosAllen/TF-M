/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "secure_utilities.h"
#include "tfm_crypto_defs.h"
#include "psa_crypto.h"
#include "tfm_crypto_veneers.h"

/* FixMe: Temporary file until the secure API layer will be implemented in the
 *        crypto service.
 */

/**
 * Stub implementation to substitute missing API from Crypto service. It just
 * copies twice the incoming hash value to the signature buffer. In this way it
 * simulates a real ECDSA P-256 over SHA256 signature generation. The size of
 * the signature will be equal with a real one.
 */
psa_status_t psa_asymmetric_sign(psa_key_slot_t key,
                                 psa_algorithm_t alg,
                                 const uint8_t *hash,
                                 size_t hash_length,
                                 uint8_t *signature,
                                 size_t signature_size,
                                 size_t *signature_length)
{
    if (2 * hash_length > signature_size) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    tfm_memcpy(signature, hash, hash_length);
    tfm_memcpy(signature + hash_length, hash, hash_length);
    *signature_length = hash_length;

    return PSA_SUCCESS;
}

void psa_key_policy_init(psa_key_policy_t *policy)
{
    /* PSA API returns void so just ignore error value returned */
    (void)tfm_crypto_veneer_key_policy_init(policy);
}

void psa_key_policy_set_usage(psa_key_policy_t *policy,
                              psa_key_usage_t usage,
                              psa_algorithm_t alg)
{
    /* PSA API returns void so just ignore error value returned */
    (void)tfm_crypto_veneer_key_policy_set_usage(policy, usage, alg);
}

psa_status_t psa_set_key_policy(psa_key_slot_t key,
                                const psa_key_policy_t *policy)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_set_key_policy(key, policy);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}

psa_status_t psa_import_key(psa_key_slot_t key,
                            psa_key_type_t type,
                            const uint8_t *data,
                            size_t data_length)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_import_key(key,
                                                  type,
                                                  data,
                                                  data_length);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}

psa_status_t psa_destroy_key(psa_key_slot_t key)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_destroy_key(key);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}

psa_status_t psa_hash_setup(psa_hash_operation_t *operation,
                            psa_algorithm_t alg)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_hash_setup(operation, alg);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}

psa_status_t psa_hash_update(psa_hash_operation_t *operation,
                             const uint8_t *input,
                             size_t input_length)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_hash_update(operation,
                                                   input,
                                                   input_length);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}

psa_status_t psa_hash_finish(psa_hash_operation_t *operation,
                             uint8_t *hash,
                             size_t hash_size,
                             size_t *hash_length)
{
    enum tfm_crypto_err_t tfm_crypto_res;

    tfm_crypto_res = tfm_crypto_veneer_hash_finish(operation,
                                                   hash,
                                                   hash_size,
                                                   hash_length);

    return TFM_CRYPTO_ERR_TO_PSA_STATUS(tfm_crypto_res);
}
