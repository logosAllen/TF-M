/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file psa_crypto_extra.h
 *
 * \brief PSA cryptography module: vendor extensions
 */

#ifndef __PSA_CRYPTO_EXTRA_H__
#define __PSA_CRYPTO_EXTRA_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \note This file is meant to be included by psa_crypto.h only
 *
 */

/**
 * \brief Library deinitialization.
 *
 * This function clears all data associated with the PSA layer,
 * including the whole key store.
 *
 * This is an Mbed TLS extension.
 */
void mbedtls_psa_crypto_free(void);

/**
 * \brief List of possible operation types
 *        supported by the TFM based implementation.
 *
 * This type is needed by the TFM Crypto service extension API.
 *
 */
enum tfm_crypto_operation_type {
    TFM_CRYPTO_CIPHER_OPERATION = 0,
    TFM_CRYPTO_MAC_OPERATION = 1,
    TFM_CRYPTO_HASH_OPERATION = 2,
    TFM_CRYPTO_KEY_POLICY = 3,

    /* Used to force the enum size */
    TFM_CRYPTO_OPERATION_TYPE_MAX = INT_MAX
};

/**
 * \brief Allocates an operation object to be used by
 *        the TFM crypto service.
 *
 * \param[in]  type Type of the operation object to allocate
 * \param[out] oper Pointer to the operation object allocated
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_alloc_operation(enum tfm_crypto_operation_type type,
                                        void **oper);
/**
 * \brief Releases an operation object that has been used
 *        used by the TFM crypto service.
 *
 * \param[in] oper Pointer to the operation object to release
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_release_operation(void *oper);

/**
 * \brief Validates an operation object previously allocated
 *        using the TFM crypto service API.
 *
 * \param[in] type Type of the operation object to validate
 * \param[in] oper Pointer to the operation object to validate
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_check_operation(enum tfm_crypto_operation_type type,
                                        void *oper);

#ifdef __cplusplus
}
#endif

#endif /* __PSA_CRYPTO_EXTRA_H__ */
