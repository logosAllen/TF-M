/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_psa_cipher.h"
#include "cc_pal_mem.h"

static psa_status_t cipher_setup(
        cc3xx_cipher_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key, size_t key_length,
        psa_algorithm_t alg,
        psa_encrypt_or_decrypt_t cipher_operation)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    psa_key_type_t key_type = attributes->core.type;
    size_t key_bits = attributes->core.bits;

    (void)key_length;

    if (!PSA_ALG_IS_CIPHER(alg)) {
        return PSA_ERROR_BAD_STATE;
    }

    operation->alg          = alg;
    operation->key_type     = key_type;
    operation->block_size   = (PSA_ALG_IS_STREAM_CIPHER(alg) ? 1 :
                               PSA_BLOCK_CIPHER_BLOCK_LENGTH(key_type));

    cc3xx_cipher_context_t *ctx = &operation->ctx;
    CC_PalMemSetZero(ctx, sizeof(cc3xx_cipher_context_t));

    ctx->cipher_operation = cipher_operation;
    ctx->iv_size = PSA_CIPHER_IV_LENGTH(key_type, alg);

    switch (operation->key_type) {
#if CC3XX_HAS_AES
        case PSA_KEY_TYPE_AES:
            cc3xx_aes_init(&ctx->aes_ctx);

            switch (ctx->cipher_operation) {
                case PSA_CRYPTO_DRIVER_ENCRYPT:
                    if (( ret = cc3xx_aes_setkey_enc(
                            &ctx->aes_ctx,
                            key,
                            key_bits) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    break;
                case PSA_CRYPTO_DRIVER_DECRYPT:
                    if (( ret = cc3xx_aes_setkey_dec(
                            &ctx->aes_ctx,
                            key,
                            key_bits) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    break;
                default:
                    return PSA_ERROR_NOT_SUPPORTED;
            }

            break;
#endif /* CC3XX_HAS_AES */
#if CC3XX_HAS_CHACHA
        case PSA_KEY_TYPE_CHACHA20:
            cc3xx_chacha20_init(&ctx->chacha_ctx);

            if (( ret = cc3xx_chacha20_setkey(
                    &ctx->chacha_ctx,
                    key) )
                != PSA_SUCCESS) {
                return ret;
            }

            break;
#endif /* CC3XX_HAS_CHACHA */
        default:
            // Software fallback
            return PSA_ERROR_NOT_SUPPORTED;
    }

    return ret;
}

psa_status_t cc3xx_cipher_encrypt_setup(
        cc3xx_cipher_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key, size_t key_length,
        psa_algorithm_t alg)
{
    return (cipher_setup(operation,
                         attributes,
                         key, key_length,
                         alg,
                         PSA_CRYPTO_DRIVER_ENCRYPT));
}

psa_status_t cc3xx_cipher_decrypt_setup(
        cc3xx_cipher_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key, size_t key_length,
        psa_algorithm_t alg)
{
    return (cipher_setup(operation,
                         attributes,
                         key, key_length,
                         alg,
                         PSA_CRYPTO_DRIVER_DECRYPT));
}

psa_status_t cc3xx_cipher_set_iv(
        cc3xx_cipher_operation_t *operation,
        const uint8_t *iv, size_t iv_length)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    cc3xx_cipher_context_t *ctx = &operation->ctx;

    if (iv_length > AES_IV_SIZE) {
        return PSA_ERROR_NOT_SUPPORTED;
    }

    if (iv_length != 0) {
        CC_PalMemCopy(ctx->iv, iv, iv_length);
        ctx->iv_size =  iv_length;
    }

    ret = PSA_SUCCESS;

    if (operation->key_type == PSA_KEY_TYPE_CHACHA20) {
        if (( ret = cc3xx_chacha20_starts(
                &ctx->chacha_ctx,
                iv,
                0U) )
            != PSA_SUCCESS) {
            return ret;
        }
    }

    return ret;
}

psa_status_t cc3xx_cipher_update(
        cc3xx_cipher_operation_t *operation,
        const uint8_t *input, size_t input_length,
        uint8_t *output, size_t output_size, size_t *output_length)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t block_size = operation->block_size;
    size_t expected_output_size;

    if (!PSA_ALG_IS_STREAM_CIPHER(operation->alg)) {
        expected_output_size =
                (operation->ctx.unprocessed_size + input_length)
                /operation->block_size * operation->block_size;
    } else {
        expected_output_size = input_length;
    }

    if (output_size < expected_output_size) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    *output_length = 0;

    cc3xx_cipher_context_t *ctx = &operation->ctx;
    size_t copy_len;

    switch (operation->key_type) {
#if CC3XX_HAS_AES
        case PSA_KEY_TYPE_AES:
            switch (operation->alg) {
#if CC3XX_HAS_ALG_ECB
                case PSA_ALG_ECB_NO_PADDING:
                    if (input_length < block_size -
                        ctx->unprocessed_size) {
                        memcpy(&(ctx->unprocessed_data
                                [ctx->unprocessed_size]),
                               input,
                               input_length);

                        ctx->unprocessed_size += input_length;
                        return PSA_SUCCESS;
                    }

                    if (0 != ctx->unprocessed_size) {
                        copy_len = block_size - ctx->unprocessed_size;

                        memcpy(&(ctx->unprocessed_data
                                [ctx->unprocessed_size]),
                               input,
                               copy_len);
                        if (( ret = cc3xx_aes_crypt_ecb(
                                &ctx->aes_ctx,
                                block_size,
                                ctx->unprocessed_data,
                                output) )
                            != PSA_SUCCESS) {
                            return ret;
                        }

                        ctx->unprocessed_size = 0;

                        *output_length = block_size;
                        output       += block_size;

                        input         += copy_len;
                        input_length  -= copy_len;
                    }

                    if (0 != input_length) {
                        copy_len = input_length % block_size;
                        memcpy(ctx->unprocessed_data,
                               &(input[copy_len]),
                               copy_len);

                        ctx->unprocessed_size += copy_len;

                        input_length  -= copy_len;
                    }

                    if (0 != input_length) {
                        if (( ret = cc3xx_aes_crypt_ecb(
                                &ctx->aes_ctx,
                                input_length,
                                input,
                                output) )
                            != PSA_SUCCESS) {
                            return ret;
                        }

                        *output_length = input_length;
                    }

                    break;
#endif /* CC3XX_HAS_ALG_ECB */
#if CC3XX_HAS_ALG_CBC
                case PSA_ALG_CBC_NO_PADDING:
                    if (input_length < block_size -
                        ctx->unprocessed_size) {
                        memcpy(&(ctx->unprocessed_data
                                [ctx->unprocessed_size]),
                               input,
                               input_length);

                        ctx->unprocessed_size += input_length;
                        return PSA_SUCCESS;
                    }

                    if (0 != ctx->unprocessed_size) {
                        copy_len = block_size - ctx->unprocessed_size;

                        memcpy(&(ctx->unprocessed_data
                                [ctx->unprocessed_size]),
                               input,
                               copy_len);
                        if (( ret = cc3xx_aes_crypt_cbc(
                                &ctx->aes_ctx,
                                block_size,
                                ctx->iv,
                                ctx->unprocessed_data,
                                output) )
                            != PSA_SUCCESS) {
                            return ret;
                        }

                        ctx->unprocessed_size = 0;

                        *output_length = block_size;
                         output       += block_size;

                        input         += copy_len;
                        input_length  -= copy_len;
                    }

                    if (0 != input_length) {
                        copy_len = input_length % block_size;
                        memcpy(ctx->unprocessed_data,
                               &(input[copy_len]),
                               copy_len);

                        ctx->unprocessed_size += copy_len;

                        input_length  -= copy_len;
                    }

                    if (0 != input_length) {
                        if (( ret = cc3xx_aes_crypt_cbc(
                                &ctx->aes_ctx,
                                input_length,
                                ctx->iv,
                                input,
                                output) )
                            != PSA_SUCCESS) {
                            return ret;
                        }

                        *output_length = input_length;
                    }

                    break;
#endif /* CC3XX_HAS_ALG_CBC */
#if CC3XX_HAS_ALG_CTR
                case PSA_ALG_CTR:
                    if (( ret = cc3xx_aes_crypt_ctr(
                            &ctx->aes_ctx,
                            input_length,
                            ctx->iv,
                            input,
                            output) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    *output_length = input_length;

                    break;
#endif /* CC3XX_HAS_ALG_CTR */
#if CC3XX_HAS_ALG_OFB
                case PSA_ALG_OFB:
                    if (( ret = cc3xx_aes_crypt_ofb(
                            &ctx->aes_ctx,
                            input_length,
                            ctx->iv,
                            input,
                            output) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    *output_length = input_length;

                    break;
#endif /* CC3XX_HAS_ALG_OFB */
                default:
                    return PSA_ERROR_NOT_SUPPORTED;
            }

            if (*output_length > output_size) {
                return PSA_ERROR_CORRUPTION_DETECTED;
            }

            break;
#endif /* CC3XX_HAS_AES */
#if CC3XX_HAS_CHACHA
        case PSA_KEY_TYPE_CHACHA20:
            if (( ret = cc3xx_chacha20_update(
                    &ctx->chacha_ctx,
                    input_length,
                    input,
                    output) )
                != PSA_SUCCESS) {
                return ret;
            }

            *output_length = input_length;

            break;
#endif /* CC3XX_HAS_CHACHA */
        default:
            // Software fallback
            return PSA_ERROR_NOT_SUPPORTED;
    }

    return ret;
}

psa_status_t cc3xx_cipher_finish(
        cc3xx_cipher_operation_t *operation,
        uint8_t *output,
        size_t output_size,
        size_t *output_length)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    cc3xx_cipher_context_t *ctx = &operation->ctx;

    if (0 != ctx->unprocessed_size &&
        operation->alg == PSA_ALG_CBC_NO_PADDING)
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    switch (operation->key_type) {
#if CC3XX_HAS_AES
        case PSA_KEY_TYPE_AES:
            switch (operation->alg) {
#if CC3XX_HAS_ALG_ECB
                case PSA_ALG_ECB_NO_PADDING:
                    if (( ret = cc3xx_aes_crypt_ecb(
                            &ctx->aes_ctx,
                            output_size,
                            ctx->unprocessed_data,
                            output) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    *output_length = 0;

                    break;
#endif /* CC3XX_HAS_ALG_ECB */
#if CC3XX_HAS_ALG_CBC
                case PSA_ALG_CBC_NO_PADDING:
                    if (( ret = cc3xx_aes_crypt_cbc(
                            &ctx->aes_ctx,
                            output_size,
                            ctx->iv,
                            ctx->unprocessed_data,
                            output) )
                        != PSA_SUCCESS) {
                        return ret;
                    }

                    *output_length = 0;

                    break;
#endif /* CC3XX_HAS_ALG_CBC */
#if CC3XX_HAS_ALG_CTR
                case PSA_ALG_CTR:
                    return PSA_SUCCESS;
#endif /* CC3XX_HAS_ALG_CTR */
#if CC3XX_HAS_ALG_OFB
                case PSA_ALG_OFB:
                    return PSA_SUCCESS;
#endif /* CC3XX_HAS_ALG_OFB */
                default:
                    return PSA_ERROR_NOT_SUPPORTED;
            }
            break;
#endif /* CC3XX_HAS_AES */
#if CC3XX_HAS_CHACHA
        case PSA_KEY_TYPE_CHACHA20:
            return PSA_SUCCESS;
#endif /* CC3XX_HAS_CHACHA */
        default:
            // Software fallback
            ret = PSA_ERROR_NOT_SUPPORTED;
    }

    return ret;
}

psa_status_t cc3xx_cipher_abort(cc3xx_cipher_operation_t *operation)
{
    cc3xx_cipher_context_t *ctx = &operation->ctx;

    switch (operation->key_type) {
#if CC3XX_HAS_AES
        case PSA_KEY_TYPE_AES:
            cc3xx_aes_free(&ctx->aes_ctx);
            break;
#endif /* CC3XX_HAS_AES */
#if CC3XX_HAS_CHACHA
        case PSA_KEY_TYPE_CHACHA20:
            cc3xx_chacha20_free(&ctx->chacha_ctx);
            return PSA_ERROR_NOT_SUPPORTED;
#endif /* CC3XX_HAS_CHACHA */
        default:
            // Software fallback
            return PSA_ERROR_NOT_SUPPORTED;
    }

    CC_PalMemSetZero(ctx, sizeof(cc3xx_cipher_context_t));

    return PSA_SUCCESS;
}
