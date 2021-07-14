/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_CRYPTO_PRIMITIVES_H
#define CC3XX_CRYPTO_PRIMITIVES_H

#define CC3XX_AES_CONTEXT_SIZE_IN_WORDS 24
#define CC3XX_MAX_BLOCK_LENGTH          16
#define CC3XX_MAX_IV_LENGTH             16

typedef struct
{
    uint32_t buf[CC3XX_AES_CONTEXT_SIZE_IN_WORDS];
} cc3xx_aes_context_t;

typedef struct
{
    psa_encrypt_or_decrypt_t cipher_operation;
    uint8_t unprocessed_data[CC3XX_MAX_BLOCK_LENGTH];
    size_t  unprocessed_size;
    uint8_t iv[CC3XX_MAX_IV_LENGTH];
    size_t  iv_size;
#if CC3XX_HAS_AES
    cc3xx_aes_context_t aes_ctx;
#endif /* CC3XX_HAS_AES */
} cc3xx_cipher_context_t;

typedef struct {
    psa_algorithm_t alg;
    psa_key_type_t key_type;
    size_t block_size;
    union {
        unsigned int dummy;
        cc3xx_cipher_context_t cipher;
    } ctx;
} cc3xx_cipher_operation_t;

#endif//CC3XX_CRYPTO_PRIMITIVES_H