/*
 * t_cose_crypto_psa.c
 *
 * Copyright 2019, Laurence Lundblade
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.mdE.
 */

#include "t_cose_crypto.h"
#include "psa_crypto.h"
#include "t_cose_defines.h"


/**
 * \file t_cose_crypto_psa.c
 *
 * \brief Example t_cose crypto adaptation layer for PSA.
 *
 * This is an example implementation of the t_cose cryptographic
 * adaption layer for the PSA architecture. It uses the PSA crypto
 * functions to fulfil the t_cose_crypto functions needed by t_cose.
 *
 * This has been run off-target, but not on target or properly
 * integrated so it should be considered untested example code.
 */


/*
 * See documentation in t_cose_crypto.h
 */
enum t_cose_err_t
t_cose_crypto_pub_key_sign(int32_t cose_alg_id,
                           int32_t key_select,
                           struct useful_buf_c hash_to_sign,
                           struct useful_buf signature_buffer,
                           struct useful_buf_c *signature)
{
    enum t_cose_err_t   return_value;
    psa_status_t        result_value;

    const size_t sig_size = t_cose_signature_size(cose_alg_id);

    (void)key_select;  /* unused parameter */

    if(sig_size > signature_buffer.len) {
        return T_COSE_ERR_SIG_BUFFER_SIZE;
    }

    result_value = psa_asymmetric_sign(/* TODO: key select */
                                       0,
                                       /* TODO: algorithm select */
                                       0,
                                       /* bytes to sign */
                                       hash_to_sign.ptr,
                                       hash_to_sign.len,
                                       NULL,
                                       0,
                                       /* Buffer destination for sig */
                                       signature_buffer.ptr,
                                       signature_buffer.len,
                                       /* length of completed sig */
                                       &(signature->len));
    signature->ptr = signature_buffer.ptr;
    /* TODO: error processing  */
    (void)result_value; /* unused variable until error processing
                         is implemented */
    return_value = T_COSE_SUCCESS;

    return return_value;
}



/*
 * See documentation in t_cose_crypto.h
 */
enum t_cose_err_t
t_cose_crypto_pub_key_verify(int32_t cose_alg_id,
                             int32_t key_select,
                             struct useful_buf_c key_id,
                             struct useful_buf_c hash_to_verify,
                             struct useful_buf_c signature)
{
    (void)cose_alg_id; /* unused parameter */
    (void)key_select;  /* unused parameter */
    (void)signature;  /* unused parameter */
    (void)hash_to_verify;  /* unused parameter */
    (void)key_id;  /* unused parameter */

    /* TODO: This is a stub for now */
    return T_COSE_SUCCESS;
}


/*
 * See documentation in t_cose_crypto.h
 */
enum t_cose_err_t
t_cose_crypto_get_ec_pub_key(int32_t    key_select,
                             struct useful_buf_c kid,
                             int32_t   *cose_curve_id,
                             struct useful_buf buf_to_hold_x_coord,
                             struct useful_buf buf_to_hold_y_coord,
                             struct useful_buf_c  *x_coord,
                             struct useful_buf_c  *y_coord)
{
    /* This is just a stub that returns fake keys */
    struct useful_buf_c x;
    struct useful_buf_c y;

    (void)key_select;  /* unused parameter */
    (void)kid;  /* unused parameter */

    x = USEFUL_BUF_FROM_SZ_LITERAL("xxxxxxxx9xxxxxxxxx9xxxxxxxxx9xx2");
    y = USEFUL_BUF_FROM_SZ_LITERAL("yyyyyyyy9yyyyyyyyy9yyyyyyyyy9yy2");

    /* useful_buf_copy does size checking */
    *x_coord = useful_buf_copy(buf_to_hold_x_coord, x);
    *y_coord = useful_buf_copy(buf_to_hold_y_coord, y);

    if(useful_buf_c_is_null(*x_coord) ||
       useful_buf_c_is_null(*y_coord)) {
        return T_COSE_ERR_KEY_BUFFER_SIZE;
    }

    *cose_curve_id = COSE_ELLIPTIC_CURVE_P_256;

    return T_COSE_SUCCESS;
}


/**
 * \brief Check some of the sizes for hash implementation.
 *
 * \return  Value from \ref t_cose_err_t error if sizes are not correct.
 *
 * It makes sure the constants in the header file match the local
 * implementation.  This gets evaluated at compile time and will
 * optimize out to nothing when all checks pass.
 */
static inline enum t_cose_err_t check_hash_sizes()
{
    if(T_COSE_CRYPTO_SHA256_SIZE != PSA_HASH_SIZE(PSA_ALG_SHA_256)) {
        return T_COSE_ERR_HASH_GENERAL_FAIL;
    }

    return T_COSE_SUCCESS;
}


/**
 * \brief Context for PSA hash adaptation.
 *
 * Hash context for PSA hash implementation. This is fit into and cast
 * to/from struct \ref t_cose_crypto_hash.
 */
struct t_cose_crypto_hash_psa {
    psa_status_t         status;
    psa_hash_operation_t operation;
};


/**
 * \brief Convert COSE algorithm ID to a PSA algorithm ID
 *
 * \param[in] cose_hash_alg_id   The COSE-based ID for the
 *
 * \return PSA-based hash algorithm ID, or MD4 in the case of error.
 *
 */
static inline psa_algorithm_t cose_hash_alg_id_to_psa(int32_t cose_hash_alg_id)
{
    psa_algorithm_t return_value;

    switch(cose_hash_alg_id) {

    case COSE_ALG_SHA256_PROPRIETARY:
        return_value = PSA_ALG_SHA_256;
        break;

    default:
        return_value = PSA_ALG_MD4;
        break;
    }

    return return_value;
}


/*
 * See documentation in t_cose_crypto.h
 */
enum t_cose_err_t t_cose_crypto_hash_start(struct t_cose_crypto_hash *hash_ctx,
                                           int32_t cose_hash_alg_id)
{
    psa_status_t                    result;
    enum t_cose_err_t               return_value;
    struct t_cose_crypto_hash_psa  *psa_hash_ctx;

    /*
     * These next 3 lines optimize to nothing except when there is
     * failure.
     */
    return_value = check_hash_sizes();
    if(return_value) {
        goto Done;
    }

    /*
     * This mostly turns into a compile-time check. If it succeeds,
     * then it optimizes out to nothing. If it fails it will
     * short-circuit this function to always create an error.
     */
    if(sizeof(struct t_cose_crypto_hash) <
       sizeof(struct t_cose_crypto_hash_psa)) {
        return_value = T_COSE_ERR_HASH_GENERAL_FAIL;
        goto Done;
    }
    psa_hash_ctx = (struct t_cose_crypto_hash_psa *)hash_ctx;

    result = psa_hash_start(&psa_hash_ctx->operation,
                            cose_hash_alg_id_to_psa(cose_hash_alg_id));
    if(result == PSA_ERROR_NOT_SUPPORTED) {
        return_value = T_COSE_ERR_UNSUPPORTED_HASH;
    } else if(result == PSA_SUCCESS) {
        psa_hash_ctx->status = PSA_SUCCESS;
        return_value = T_COSE_SUCCESS;
    } else {
        return_value = T_COSE_ERR_HASH_GENERAL_FAIL;
    }

Done:
    return return_value;
}

/*
 * See documentation in t_cose_crypto.h
 */
void t_cose_crypto_hash_update(struct t_cose_crypto_hash *hash_ctx,
                               struct useful_buf_c data_to_hash)
{
    struct t_cose_crypto_hash_psa *psa_hash_ctx;

    /*
     * This mostly turns into a compile-time check. If it succeeds,
     * then it optimizes out to nothing. If it fails it will
     * short-circuit this function to always create an error.
     */
    if(sizeof(struct t_cose_crypto_hash) <
       sizeof(struct t_cose_crypto_hash_psa)) {
        return;
    }
    psa_hash_ctx = (struct t_cose_crypto_hash_psa *)hash_ctx;

    if(psa_hash_ctx->status == PSA_SUCCESS) {
        if(data_to_hash.ptr != NULL) {
            psa_hash_ctx->status = psa_hash_update(&psa_hash_ctx->operation,
                                                   data_to_hash.ptr,
                                                   data_to_hash.len);
        } else {
            /* This allows for NULL buffers to be passed in all the
             * way at the top of signer or token creator when all that
             * is happening is the size of the result is being
             * computed
             */
        }
    }
}

/*
 * See documentation in t_cose_crypto.h
 */
enum t_cose_err_t
t_cose_crypto_hash_finish(struct t_cose_crypto_hash *hash_ctx,
                          struct useful_buf buffer_to_hold_result,
                          struct useful_buf_c *hash_result)
{
    psa_status_t                   result;
    enum t_cose_err_t              return_value;
    struct t_cose_crypto_hash_psa *psa_hash_ctx;

    /*
     * This mostly turns into a compile-time check. If it succeeds,
     * then it optimizes out to nothing. If it fails it will
     * short-circuit this function to always create an error.
     */
    if(sizeof(struct t_cose_crypto_hash) <
       sizeof(struct t_cose_crypto_hash_psa)) {
        return_value = T_COSE_ERR_HASH_GENERAL_FAIL;
        goto Done;
    }
    psa_hash_ctx = (struct t_cose_crypto_hash_psa *)hash_ctx;

    if(psa_hash_ctx->status == PSA_SUCCESS) {
        result = psa_hash_finish(&psa_hash_ctx->operation,
                                 buffer_to_hold_result.ptr,
                                 buffer_to_hold_result.len,
                                 &(hash_result->len));
        if(result == PSA_SUCCESS) {
            hash_result->ptr = buffer_to_hold_result.ptr;
            return_value =  T_COSE_SUCCESS;
        } else if(result == PSA_ERROR_BUFFER_TOO_SMALL) {
            return_value =  T_COSE_ERR_HASH_BUFFER_SIZE;
        } else {
            return_value =  T_COSE_ERR_HASH_GENERAL_FAIL;
        }
    } else {
        return_value =  T_COSE_ERR_HASH_GENERAL_FAIL;
    }

Done:
    return return_value;
}
