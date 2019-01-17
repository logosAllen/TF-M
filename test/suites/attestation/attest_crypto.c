/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "t_cose/src/t_cose_crypto.h"
#include "tfm_crypto_defs.h"
#include "psa_crypto.h"

static psa_hash_operation_t hash_handle;

enum t_cose_err_t
t_cose_crypto_pub_key_verify(int32_t cose_alg_id,
                             int32_t key_select,
                             struct useful_buf_c key_id,
                             struct useful_buf_c hash_to_verify,
                             struct useful_buf_c signature)
{
    /* FixMe: Implement signature check */

    return T_COSE_SUCCESS;
}
enum t_cose_err_t
t_cose_crypto_hash_start(struct t_cose_crypto_hash *hash_ctx,
                         int32_t cose_hash_alg_id)
{
    enum t_cose_err_t cose_ret = T_COSE_SUCCESS;
    psa_status_t crypto_ret;

    crypto_ret = psa_hash_setup(&hash_handle, PSA_ALG_SHA_256);

    if (crypto_ret == PSA_ERROR_NOT_SUPPORTED) {
        cose_ret = T_COSE_ERR_UNSUPPORTED_HASH;
    } else if (crypto_ret != PSA_SUCCESS) {
        cose_ret = T_COSE_ERR_HASH_GENERAL_FAIL;
    }

    return cose_ret;
}

void t_cose_crypto_hash_update(struct t_cose_crypto_hash *hash_ctx,
                               struct useful_buf_c data_to_hash)
{
    if (data_to_hash.ptr != NULL) {
        psa_hash_update(&hash_handle, data_to_hash.ptr, data_to_hash.len);
    } else {
        /* Intentionally do nothing, just computing the size of the token */
    }
}

enum t_cose_err_t
t_cose_crypto_hash_finish(struct t_cose_crypto_hash *hash_ctx,
                          struct useful_buf buffer_to_hold_result,
                          struct useful_buf_c *hash_result)
{
    enum t_cose_err_t cose_ret = T_COSE_SUCCESS;
    psa_status_t crypto_ret;

    crypto_ret = psa_hash_finish(&hash_handle,
                                 buffer_to_hold_result.ptr,
                                 buffer_to_hold_result.len,
                                 &(hash_result->len));

    if (crypto_ret == PSA_ERROR_BUFFER_TOO_SMALL) {
        cose_ret = T_COSE_ERR_HASH_BUFFER_SIZE;
    } else if (crypto_ret != PSA_SUCCESS) {
        cose_ret = T_COSE_ERR_HASH_GENERAL_FAIL;
    }

    if (cose_ret == T_COSE_SUCCESS) {
        hash_result->ptr = buffer_to_hold_result.ptr;
    }

    return crypto_ret;
}
