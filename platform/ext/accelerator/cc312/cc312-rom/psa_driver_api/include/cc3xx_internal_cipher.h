/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_INTERNAL_CIPHER_H__
#define __CC3XX_INTERNAL_CIPHER_H__

/** \file cc3xx_internal_cipher.h
 *
 * This file contains internal functions required by the interface
 * modules to require AES/CHACHA functionalities from the low level driver,
 * either in unauthenticated or authenticated modes.
 *
 */

#include "psa/crypto.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief A function that takes care of setting up the underlying low level
 *        driver for either AES based or CHACHA based encryption/decryption
 *        with or without authenticated data. To complete the initialisation
 *        the \ref cc3xx_internal_cipher_setup_complete must be called
 *
 * @param[out] operation  Pointer to a cc3xx_cipher_operation_t or cc3xx_aead_operation_t
 * @param[in]  attributes Attributes of the key to be set up on the context
 * @param[in]  key        Buffer containing the key
 * @param[in]  key_length Size in bytes of the key
 * @param[in]  alg        Algorithm to be used with the key
 * @param[in]  dir        Ciphering direction, i.e. encrypt or decrypt
 * @return psa_status_t
 */
psa_status_t cc3xx_internal_cipher_setup_init(
        cc3xx_cipher_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key, size_t key_length,
        psa_algorithm_t alg,
        psa_encrypt_or_decrypt_t dir);

/**
 * @brief A function that takes care of completing the initialization of the low
 *        level driver for either AES based or CHACHA based encryption/decryption,
 *        with or without authenticated data. It must always be called after a call
 *        to \ref cc3xx_internal_cipher_setup_init
 *
 * @param[in,out] operation Pointer to a cc3xx_cipher_operation_t or cc3xx_aead_operation_t
 * @param[in]     iv        IV or nonce to be used to complete the init
 * @param[in]     iv_length Size in bytes of the iv buffer
 * @return psa_status_t
 */
psa_status_t cc3xx_internal_cipher_setup_complete(
        cc3xx_cipher_operation_t *operation,
        const uint8_t *iv, size_t iv_length);

#ifdef __cplusplus
}
#endif
#endif /* __CC3XX_INTERNAL_CIPHER_H__ */
