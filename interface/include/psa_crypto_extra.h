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
 * \brief List of possible PSA operation types
 *        supported by the TFM based implementation.
 *
 * This is a TFM Crypto service extension.
 *
 */
enum tfm_crypto_psa_operation_type {
    PSA_CIPHER_OPERATION = 0,
    PSA_MAC_OPERATION = 1,
    PSA_HASH_OPERATION = 2,

    /* Used to force the enum size */
    PSA_OPERATION_MAX = INT_MAX
};

/**
 * \brief Allocates a PSA compliant operation object to be used by
 *        the TFM crypto service.
 *
 * \param[in]  type Type of the operation object to allocate
 * \param[out] oper Handle to the operation object allocated
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_psa_alloc_operation(enum tfm_crypto_psa_operation_type type,
                                                                   void **oper);
/**
 * \brief Releases a PSA compliant operation object that has been used
 *        used by the TFM crypto service.
 *
 * \param[in] oper Handle to the operation object to release
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_psa_release_operation(void *oper);

/**
 * \brief Validates a PSA compliant operation object previously allocated
 *        using the TFM crypto service.
 *
 * \param[in] type Type of the operation object to validate
 * \param[in] oper Handle to the operation object to validate
 *
 * \return Returns values as described in \ref psa_status_t
 */
psa_status_t tfm_psa_check_operation(enum tfm_crypto_psa_operation_type type,
                                                                    void *oper);

#ifdef __cplusplus
}
#endif

#endif /* __PSA_CRYPTO_EXTRA_H__ */
