/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_CRYPTO_PRIMITIVES_H
#define CC3XX_CRYPTO_PRIMITIVES_H

#include "psa/crypto_types.h"
#include "psa/crypto_driver_common.h"

#include "aes_driver.h"
#include "chacha_driver.h"

typedef struct {
    psa_encrypt_or_decrypt_t cipher_operation;
    uint8_t unprocessed_data[AES_BLOCK_SIZE];
    size_t  unprocessed_size;
    uint8_t iv[AES_IV_SIZE];
    size_t  iv_size;
#if CC3XX_HAS_AES
    AesContext_t aes_ctx;
#endif /* CC3XX_HAS_AES */
#if CC3XX_HAS_CHACHA
    ChachaContext_t chacha_ctx;
#endif /* CC3XX_HAS_CHACHA */
} cc3xx_cipher_context_t;

typedef struct {
    psa_algorithm_t alg;
    psa_key_type_t key_type;
    size_t block_size;
    cc3xx_cipher_context_t ctx;
} cc3xx_cipher_operation_t;

#endif /* CC3XX_CRYPTO_PRIMITIVES_H */
