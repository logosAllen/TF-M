/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_INTERNAL_AES_H
#define CC3XX_INTERNAL_AES_H

#include "cc3xx_crypto_primitives.h"

/**
 * \brief    Initialize the specified AES context.
 */
void cc3xx_aes_init(AesContext_t *ctx);

/**
 * \brief   Release and clear the specified AES context.
 */
void cc3xx_aes_free(AesContext_t *ctx);

/**
 * \brief   Set the encryption key.
 */
psa_status_t cc3xx_aes_setkey_enc(
        AesContext_t *ctx,
        const uint8_t *key,
        size_t key_bits);

/**
 * \brief   Set the decryption key.
 */
psa_status_t cc3xx_aes_setkey_dec(
        AesContext_t *ctx,
        const uint8_t *key,
        size_t key_bits);

#if CC3XX_HAS_ALG_ECB
/**
 * \brief   AES-ECB block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_ecb(
        AesContext_t *ctx,
        size_t length,
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_ECB */

#if CC3XX_HAS_ALG_CBC
/**
 * \brief   AES-CBC block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_cbc(
        AesContext_t *ctx,
        size_t length,
        uint8_t iv[AES_IV_SIZE],
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_CBC */

#if CC3XX_HAS_ALG_CTR
/**
 * \brief   AES-CTR block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_ctr(
        AesContext_t *ctx,
        size_t length,
        uint8_t iv[AES_IV_SIZE],
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_CTR */

#if CC3XX_HAS_ALG_OFB
/**
 * \brief   AES-OFB block encryption/decryption.
 */
psa_status_t cc3xx_aes_crypt_ofb(
        AesContext_t *ctx,
        size_t length,
        uint8_t iv[AES_IV_SIZE],
        const uint8_t *input,
        uint8_t *output);
#endif /* CC3XX_HAS_ALG_OFB */

#endif /* CC3XX_INTERNAL_AES_H */
