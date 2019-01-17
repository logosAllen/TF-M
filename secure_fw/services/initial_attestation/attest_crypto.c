/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "t_cose/src/t_cose_crypto.h"
#include "psa_initial_attestation_api.h"
#include "attestation_key.h"
#include "tfm_plat_defs.h"
#include "tfm_plat_crypto_keys.h"
#include "secure_utilities.h"
#include "tfm_crypto_defs.h"
#include "psa_crypto.h"

static psa_hash_operation_t hash_handle;

enum t_cose_err_t
t_cose_crypto_pub_key_sign(int32_t cose_alg_id,
                           int32_t key_select,
                           struct useful_buf_c hash_to_sign,
                           struct useful_buf signature_buffer,
                           struct useful_buf_c *signature)
{
    enum t_cose_err_t cose_ret = T_COSE_SUCCESS;
    enum psa_attest_err_t attest_ret;
    psa_status_t crypto_ret;

    /* Avoid compiler warning due to unused argument */
    (void)key_select;
    (void)cose_alg_id;

    /* FixMe: Registration of key(s) should not be done by attestation service.
     *        Later crypto service is going to get the attestation key from
     *        platform layer.
     */
    attest_ret = attest_register_initial_attestation_key();
    if (attest_ret != PSA_ATTEST_ERR_SUCCESS) {
        cose_ret = T_COSE_ERR_FAIL;
        goto error;
    }

    crypto_ret = psa_asymmetric_sign(ATTEST_PRIVATE_KEY_SLOT,
                                     0, /* FixMe: algorithm ID */
                                     hash_to_sign.ptr,
                                     hash_to_sign.len,
                                     signature_buffer.ptr, /* Sig buf */
                                     signature_buffer.len, /* Sig buf size */
                                     &(signature->len));   /* Sig length */

    if (crypto_ret != PSA_SUCCESS) {
        cose_ret = T_COSE_ERR_FAIL;
        goto error;
    } else {
        signature->ptr = signature_buffer.ptr;
    }

    attest_ret = attest_unregister_initial_attestation_key();
    if (attest_ret != PSA_ATTEST_ERR_SUCCESS) {
        cose_ret = T_COSE_ERR_FAIL;
        goto error;
    }

error:
    return cose_ret;
}

enum t_cose_err_t
t_cose_crypto_get_ec_pub_key(int32_t key_select,
                             struct useful_buf_c kid,
                             int32_t *cose_curve_id,
                             struct useful_buf buf_to_hold_x_coord,
                             struct useful_buf buf_to_hold_y_coord,
                             struct useful_buf_c *x_coord,
                             struct useful_buf_c *y_coord)
{
    enum tfm_plat_err_t plat_res;
    enum ecc_curve_t cose_curve;
    struct ecc_key_t attest_key = {0};
    uint8_t  key_buf[ECC_P_256_KEY_SIZE];

    /* Avoid compiler warning due to unused argument */
    (void)key_select;

    /* Get the initial attestation key */
    plat_res = tfm_plat_get_initial_attest_key(key_buf, sizeof(key_buf),
                                               &attest_key, &cose_curve);

    /* Check the availability of the private key */
    if (plat_res != TFM_PLAT_ERR_SUCCESS ||
        attest_key.pubx_key == NULL ||
        attest_key.puby_key == NULL) {
        return T_COSE_ERR_KEY_BUFFER_SIZE;
    }

    *cose_curve_id = (int32_t)cose_curve;

    /* Check buffer size to avoid overflow */
    if (buf_to_hold_x_coord.len < attest_key.pubx_key_size) {
        return T_COSE_ERR_KEY_BUFFER_SIZE;
    }

    /* Copy the X coordinate of the public key to the buffer */
    tfm_memcpy(buf_to_hold_x_coord.ptr,
               (const void *)attest_key.pubx_key,
               attest_key.pubx_key_size);

    /* Update size */
    buf_to_hold_x_coord.len = attest_key.pubx_key_size;

    /* Check buffer size to avoid overflow */
    if (buf_to_hold_y_coord.len < attest_key.puby_key_size) {
        return T_COSE_ERR_KEY_BUFFER_SIZE;
    }

    /* Copy the Y coordinate of the public key to the buffer */
    tfm_memcpy(buf_to_hold_y_coord.ptr,
               (const void *)attest_key.puby_key,
               attest_key.puby_key_size);

    /* Update size */
    buf_to_hold_y_coord.len = attest_key.puby_key_size;

    x_coord->ptr = buf_to_hold_x_coord.ptr;
    x_coord->len = buf_to_hold_x_coord.len;
    y_coord->ptr = buf_to_hold_y_coord.ptr;
    y_coord->len = buf_to_hold_y_coord.len;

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
