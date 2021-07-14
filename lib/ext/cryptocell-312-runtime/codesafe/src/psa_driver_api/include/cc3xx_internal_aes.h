/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_INTERNAL_AES_H
#define CC3XX_INTERNAL_AES_H

#include "psa/crypto.h"

#include "cc3xx_crypto_primitives.h"

/**
* \brief    Initialize the specified AES context.
*/
void cc3xx_aes_init(cc3xx_aes_context_t *ctx);

/**
 * \brief   Release and clear the specified AES context.
 */
void cc3xx_aes_free(cc3xx_aes_context_t *ctx);

/**
 * \brief   Set the encryption key.
 */
psa_status_t cc3xx_aes_setkey_enc(
        cc3xx_aes_context_t *ctx,
        const uint8_t *key,
        size_t key_bits);

/**
 * \brief   Set the decryption key.
 */
psa_status_t cc3xx_aes_setkey_dec(
        cc3xx_aes_context_t *ctx,
        const uint8_t *key,
        size_t key_bits);

#if CC3XX_HAS_ALG_CBC
/**
 * \brief   AES-CBC block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_cbc(
        cc3xx_aes_context_t *ctx,
        psa_encrypt_or_decrypt_t cipher_operation,
        size_t length,
        uint8_t iv[16],
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_CBC */

#if CC3XX_HAS_ALG_CTR
/**
 * \brief   AES-CTR block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_ctr(
        cc3xx_aes_context_t *ctx,
        size_t length,
        const size_t *iv_off,
        uint8_t iv[16],
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_CTR */

#endif /* CC3XX_INTERNAL_AES_H */
