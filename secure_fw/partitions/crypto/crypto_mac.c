/*
 * Copyright (c) 2019-2022, Arm Limited. All rights reserved.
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

static inline psa_status_t mac_compute(psa_invec in_vec[],
                                       psa_outvec out_vec[],
                                       mbedtls_svc_key_id_t *encoded_key)
{
#ifdef CRYPTO_SINGLE_PART_FUNCS_DISABLED
    (void)in_vec;
    (void)out_vec;
    (void)encoded_key;

    return PSA_ERROR_NOT_SUPPORTED;
#else
    const uint8_t *input = in_vec[1].base;
    size_t input_length = in_vec[1].len;
    uint8_t *mac = out_vec[0].base;
    size_t mac_size = out_vec[0].len;
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;

    return psa_mac_compute(*encoded_key, iov->alg, input, input_length,
                           mac, mac_size, &out_vec[0].len);
#endif
}

static inline psa_status_t mac_verify(psa_invec in_vec[],
                                      psa_outvec out_vec[],
                                      mbedtls_svc_key_id_t *encoded_key)
{
#ifdef CRYPTO_SINGLE_PART_FUNCS_DISABLED
    (void)in_vec;
    (void)out_vec;
    (void)encoded_key;

    return PSA_ERROR_NOT_SUPPORTED;
#else
    const uint8_t *input = in_vec[1].base;
    size_t input_length = in_vec[1].len;
    const uint8_t *mac = in_vec[2].base;
    size_t mac_length = in_vec[2].len;
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;

    return psa_mac_verify(*encoded_key, iov->alg, input, input_length,
                          mac, mac_length);
#endif
}

/*!@{*/
#ifndef TFM_CRYPTO_MAC_MODULE_DISABLED
psa_status_t tfm_crypto_mac_interface(psa_invec in_vec[],
                                      psa_outvec out_vec[],
                                      mbedtls_svc_key_id_t *encoded_key)
{
    const struct tfm_crypto_pack_iovec *iov = in_vec[0].base;
    psa_status_t status = PSA_ERROR_NOT_SUPPORTED;
    psa_mac_operation_t *operation = NULL;
    uint32_t *p_handle = NULL;
    uint16_t sid = iov->function_id;

    if (sid == TFM_CRYPTO_MAC_COMPUTE_SID) {
        return mac_compute(in_vec, out_vec, encoded_key); 
    }

    if (sid == TFM_CRYPTO_MAC_VERIFY_SID) {
        return mac_verify(in_vec, out_vec, encoded_key); 
    }

    if ((sid == TFM_CRYPTO_MAC_SIGN_SETUP_SID) ||
        (sid == TFM_CRYPTO_MAC_VERIFY_SETUP_SID)) {
        p_handle = out_vec[0].base;
        *p_handle = iov->op_handle;
        status = tfm_crypto_operation_alloc(TFM_CRYPTO_MAC_OPERATION,
                                            out_vec[0].base,
                                            (void **)&operation);
    } else {
        p_handle = (uint32_t *)&iov->op_handle;
        status = tfm_crypto_operation_lookup(TFM_CRYPTO_MAC_OPERATION,
                                             iov->op_handle,
                                             (void **)&operation);
        if (sid == TFM_CRYPTO_MAC_ABORT_SID) {
            status = psa_mac_abort(operation);
            goto release_operation_and_return;
        }
    }
    if (status != PSA_SUCCESS) {
        return status;
    }

    switch (sid) {
    case TFM_CRYPTO_MAC_SIGN_SETUP_SID:
    {
        status = psa_mac_sign_setup(operation, *encoded_key, iov->alg);
        if (status != PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_MAC_VERIFY_SETUP_SID:
    {
        status = psa_mac_verify_setup(operation, *encoded_key, iov->alg);
        if (status != PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_MAC_UPDATE_SID:
    {
        const uint8_t *input = in_vec[1].base;
        size_t input_length = in_vec[1].len;

        return psa_mac_update(operation, input, input_length);
    }
    case TFM_CRYPTO_MAC_SIGN_FINISH_SID:
    {
        uint8_t *mac = out_vec[1].base;
        size_t mac_size = out_vec[1].len;
        /* Initialise mac_length to zero */
        out_vec[1].len = 0;

        status = psa_mac_sign_finish(operation, mac, mac_size, &out_vec[1].len);
        if (status == PSA_SUCCESS) {
            /* In case of success automatically release the operation */
            goto release_operation_and_return;
        }
    }
    break;
    case TFM_CRYPTO_MAC_VERIFY_FINISH_SID:
    {
        const uint8_t *mac = in_vec[1].base;
        size_t mac_length = in_vec[1].len;

        status = psa_mac_verify_finish(operation, mac, mac_length);
        if (status == PSA_SUCCESS) {
            goto release_operation_and_return;
        }
    }
    break;
    default:
        return PSA_ERROR_NOT_SUPPORTED;
    }

    return status;

release_operation_and_return:
    /* Release the operation context, ignore if the operation fails. */
    (void)tfm_crypto_operation_release(p_handle);
    return status;
}
#else /* !TFM_CRYPTO_MAC_MODULE_DISABLED */
psa_status_t tfm_crypto_mac_interface(psa_invec in_vec[],
                                      psa_outvec out_vec[],
                                      mbedtls_svc_key_id_t *encoded_key)
{
    (void)in_vec;
    (void)out_vec;
    (void)encoded_key;

    return PSA_ERROR_NOT_SUPPORTED;
}
#endif /* !TFM_CRYPTO_MAC_MODULE_DISABLED */
/*!@}*/
