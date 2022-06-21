/*
 * Copyright (c) 2018-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>

#include "tfm_mbedcrypto_include.h"

#include "tfm_crypto_api.h"
#include "tfm_crypto_defs.h"

/*!
 * \addtogroup tfm_crypto_api_shim_layer
 *
 */
static inline psa_status_t hash_compute(psa_invec in_vec[],
                                        psa_outvec out_vec[])
{
#ifdef CRYPTO_SINGLE_PART_FUNCS_DISABLED
    (void)in_vec;
    (void)out_vec;

    return PSA_ERROR_NOT_SUPPORTED;
#else
    const uint8_t *input = in_vec[1].base;
    size_t input_length = in_vec[1].len;
    uint8_t *hash = out_vec[0].base;
    size_t hash_size = out_vec[0].len;
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;

    /* Initialize hash_length to zero */
    out_vec[0].len = 0;

    return psa_hash_compute(iov->alg, input, input_length,
                            hash, hash_size, &out_vec[0].len);
#endif
}

static inline psa_status_t hash_compare(psa_invec in_vec[],
                                        psa_outvec out_vec[])
{
#ifdef CRYPTO_SINGLE_PART_FUNCS_DISABLED
    (void)in_vec;
    (void)out_vec;

    return PSA_ERROR_NOT_SUPPORTED;
#else
    const uint8_t *input = in_vec[1].base;
    size_t input_length = in_vec[1].len;
    const uint8_t *hash = in_vec[2].base;
    size_t hash_length = in_vec[2].len;
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;

    return psa_hash_compare(iov->alg, input, input_length,
                            hash, hash_length);
#endif
}

/*!@{*/
#ifndef TFM_CRYPTO_HASH_MODULE_DISABLED
psa_status_t tfm_crypto_hash_interface(psa_invec in_vec[],
                                       psa_outvec out_vec[])
{
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;
    psa_status_t status = PSA_ERROR_NOT_SUPPORTED;
    psa_hash_operation_t *operation = NULL;
    uint32_t *p_handle = NULL;
    uint16_t sid = iov->function_id;

    if (sid == TFM_CRYPTO_HASH_COMPUTE_SID) {
        return hash_compute(in_vec, out_vec);
    }

    if (sid == TFM_CRYPTO_HASH_COMPARE_SID) {
        return hash_compare(in_vec, out_vec);
    }

    if (sid == TFM_CRYPTO_HASH_SETUP_SID) {
        p_handle = out_vec[0].base;
        *p_handle = iov->op_handle;
        status = tfm_crypto_operation_alloc(TFM_CRYPTO_HASH_OPERATION,
                                            out_vec[0].base,
                                            (void **)&operation);

    } else {
        p_handle = (uint32_t *)&iov->op_handle;
        status = tfm_crypto_operation_lookup(TFM_CRYPTO_HASH_OPERATION,
                                             iov->op_handle,
                                             (void **)&operation);
        if (sid == TFM_CRYPTO_HASH_ABORT_SID) {
            status = psa_hash_abort(operation);
            goto release_operation_and_return;
        }
    }
    if (status != PSA_SUCCESS) {
        return status;
    }

    switch (sid) {
    case TFM_CRYPTO_HASH_SETUP_SID:
    {
        status = psa_hash_setup(operation, iov->alg);
        if (status != PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_HASH_UPDATE_SID:
    {
        const uint8_t *input = in_vec[1].base;
        size_t input_length = in_vec[1].len;

        return psa_hash_update(operation, input, input_length);
    }
    case TFM_CRYPTO_HASH_FINISH_SID:
    {
        uint8_t *hash = out_vec[1].base;
        size_t hash_size = out_vec[1].len;
        /* Initialise the output_length to zero */
        out_vec[1].len = 0;

        status = psa_hash_finish(operation, hash, hash_size, &out_vec[1].len);
        if (status == PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_HASH_VERIFY_SID:
    {
        const uint8_t *hash = in_vec[1].base;
        size_t hash_length = in_vec[1].len;

        status = psa_hash_verify(operation, hash, hash_length);
        if (status == PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_HASH_CLONE_SID:
    {
        psa_hash_operation_t *target_operation = NULL;
        /* handle_out is initialised here for the hash clone as a special
         * case which don't rely on the standard flow for handling
         * multipart operation contexts
         */
        uint32_t handle_clone = TFM_CRYPTO_INVALID_HANDLE;

        /* Allocate the target operation context in the secure world */
        status = tfm_crypto_operation_alloc(TFM_CRYPTO_HASH_OPERATION,
                                            &handle_clone,
                                            (void **)&target_operation);
        if (status != PSA_SUCCESS) {
            return status;
        }
        status = psa_hash_clone(operation, target_operation);
        if (status != PSA_SUCCESS) {
            (void)tfm_crypto_operation_release(&handle_clone);
            goto release_operation_and_return;
        }
    }
    break;
    default:
        return PSA_ERROR_NOT_SUPPORTED;
    }

    return status;

release_operation_and_return:
    /* Release the operation context, ignore if the release fails. */
    (void)tfm_crypto_operation_release(p_handle);
    return status;
}
#else /* !TFM_CRYPTO_HASH_MODULE_DISABLED */
psa_status_t tfm_crypto_hash_interface(psa_invec in_vec[],
                                       psa_outvec out_vec[])
{
    (void)in_vec;
    (void)out_vec;

    return PSA_ERROR_NOT_SUPPORTED;
#endif /* !TFM_CRYPTO_HASH_MODULE_DISABLED */
/*!@}*/
