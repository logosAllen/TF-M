/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <psa/crypto.h>
#include "cc_common.h"
#include "cc_pal_types.h"
#include "cc_pal_mem.h"
#include "cc_pal_abort.h"
#include "chacha_driver.h"
#include "chacha20_alt.h"
#include "poly/poly.h"

#include "internal/cc3xx_psa_aead_chacha20_poly1305.h"

/* Init context, inputs must be valid */
static void chacha20_poly1305_context_init(ChachaContext_t *context)
{
    CC_PalMemSetZero(context, sizeof(ChachaContext_t));
}

/* Clear context, inputs must be valid */
static void chacha20_poly1305_context_free(ChachaContext_t *context)
{
    CC_PalMemSetZero(context, sizeof(ChachaContext_t));
}

/* Set 256-bit key, inputs must be valid */
static void chacha20_poly1305_setkey(ChachaContext_t *context, const uint8_t *key)
{
    CC_PalMemCopy(context->keyBuf, key, MBEDTLS_CHACHA_KEY_SIZE_BYTES);
    context->cryptoKey = USER_KEY;
}

static void chacha20_init(ChachaContext_t *context)
{
    /* ............... checking the parameters validity ................... */
    /* -------------------------------------------------------------------- */
    if (NULL == context)
    {
        CC_PalAbort("ctx cannot be NULL");
    }

    context->inputDataAddrType = DLLI_ADDR;
    context->outputDataAddrType = DLLI_ADDR;
}

static void chacha20_free(ChachaContext_t *context)
{
    if (context != NULL)
    {
        CC_PalMemSetZero(context, sizeof(ChachaContext_t));
    }
}

psa_status_t chacha20_setkey(ChachaContext_t *context,
                             const unsigned char key[32])
{
    if ((context == NULL) || (key == NULL))
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    CC_PalMemCopy(context->keyBuf, key, MBEDTLS_CHACHA_KEY_SIZE_BYTES);
    context->cryptoKey = USER_KEY;

    return PSA_SUCCESS;
}

static psa_status_t chacha20_starts(ChachaContext_t *context,
                             const unsigned char nonce[12],
                             uint32_t counter)
{
    if ((context == NULL) || (nonce == NULL))
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    context->nonceSize = (chachaNonceSize_t)MBEDTLS_CHACHA_NONCE_SIZE_12BYTE_TYPE;

    /* Copy the nonce to the context */
    CC_PalMemCopy(context->nonceBuf, nonce, MBEDTLS_CHACHA_NONCE_SIZE_BYTES);

    /* init the block counter */
    context->blockCounterLsb = counter;
    context->blockCounterMsb = 0;

    return PSA_SUCCESS;
}

static psa_status_t chacha20_update(ChachaContext_t *context,
                    size_t size,
                    const unsigned char *input,
                    unsigned char *output)
{
    drvError_t drvRc;
    uintptr_t upDataOut = 0;
    uintptr_t upDataIn = 0;
    CCBuffInfo_t inBuffInfo;
    CCBuffInfo_t outBuffInfo;

    if (size != 0 && input == NULL)
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }
    if (size != 0 && output == NULL)
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }
    if (size == 0)
    {
        return PSA_SUCCESS;
    }

    upDataOut = (uintptr_t)input;
    upDataIn = (uintptr_t)output;
    if ((((upDataOut > upDataIn) && (upDataOut - upDataIn < size))) ||
        (((upDataIn > upDataOut) && (upDataIn - upDataOut < size))))
    {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    drvRc = SetDataBuffersInfo(input, size, &inBuffInfo,
                               output, size, &outBuffInfo);
    if (drvRc != 0)
    {
        CC_PAL_LOG_ERR("illegal data buffers\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    drvRc = ProcessChacha(context, &inBuffInfo, &outBuffInfo, size);
    if (drvRc != 0)
    {
        CC_PAL_LOG_ERR("\nProcessChacha failed %d", drvRc);
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    return PSA_SUCCESS;
}

static psa_status_t chacha20_poly1305_crypt(const unsigned char key[32],
                                            const unsigned char nonce[12],
                                            uint32_t counter,
                                            size_t data_len,
                                            const unsigned char *input,
                                            unsigned char *output)
{
    ChachaContext_t context;
    psa_status_t status;

    chacha20_init(&context);

    status = chacha20_setkey(&context, key);
    if (status != PSA_SUCCESS)
        goto cleanup;

    status = chacha20_starts(&context, nonce, counter);
    if (status != PSA_SUCCESS)
        goto cleanup;

    status = chacha20_update(&context, data_len, input, output);

cleanup:
    chacha20_free(&context);
    return status;
}

static psa_status_t chacha20_poly1305_crypt_and_tag(cryptoDirection_t direction,
                                                    const uint8_t *key_buffer,
                                                    size_t key_buffer_size,
                                                    size_t length,
                                                    const unsigned char nonce[12],
                                                    const unsigned char *aad,
                                                    size_t aad_len,
                                                    const unsigned char *input,
                                                    unsigned char *output,
                                                    size_t *output_length,
                                                    unsigned char tag[16])
{
    psa_status_t status = PSA_ERROR_NOT_SUPPORTED;

    int rc;
    uint8_t chachaInState[MBEDTLS_CHACHA_BLOCK_SIZE_BYTES] = {0};
    uint8_t chachaOutState[MBEDTLS_CHACHA_BLOCK_SIZE_BYTES] = {0};
    mbedtls_poly_key polyKey = {0};
    mbedtls_poly_mac polyMac = {0};
    const uint8_t *pCipherData = NULL;

    /* TODO: Do we want this on the stack? */
    ChachaContext_t context;
    chacha20_poly1305_context_init(&context);

    /* TODO: Must verify that this is true, but cryptocell code seems to expect this */
    if (key_buffer_size != 32)
    {
        status = PSA_ERROR_INVALID_ARGUMENT;
        goto cleanup;
    }
    chacha20_poly1305_setkey(&context, key_buffer);

    if (context.cryptoKey == USER_KEY && context.keyBuf == NULL)
    {
        status = PSA_ERROR_INVALID_ARGUMENT;
        goto cleanup;
    }

    if (direction == CRYPTO_DIRECTION_ENCRYPT)
    {
        pCipherData = output;
    }
    else if (direction == CRYPTO_DIRECTION_DECRYPT)
    {
        pCipherData = input;
    }
    else
    {
        status = PSA_ERROR_INVALID_ARGUMENT;
        goto cleanup;
    }

    // 1. Generate poly key
    // Calling mbedtls_chacha with data=0 is like performing the chacha block function without the encryption
    if (context.cryptoKey == USER_KEY)
    {
        rc = chacha20_poly1305_crypt((uint8_t *)context.keyBuf,
                                     nonce,
                                     0,
                                     sizeof(chachaInState),
                                     chachaInState,
                                     chachaOutState);
    }
    else
    {
        /* TODO: shadow_crypt */
        status = PSA_ERROR_NOT_SUPPORTED;
        goto cleanup;
    }

    if (rc != 0)
    {
        status = PSA_ERROR_DATA_INVALID;
        goto cleanup;
    }
    // poly key defined as the first 32 bytes of chacha output.
    CC_PalMemCopy(polyKey, chachaOutState, sizeof(polyKey));

    // 2. Encryption pDataIn
    if (direction == CRYPTO_DIRECTION_ENCRYPT)
    {
        if (context.cryptoKey == USER_KEY)
        {
            rc = chacha20_poly1305_crypt((uint8_t *)context.keyBuf,
                                         nonce,
                                         1,
                                         length,
                                         input,
                                         output);
        }
        else
        {
            /* TODO: shadow_crypt */
            status = PSA_ERROR_NOT_SUPPORTED;
            goto cleanup;
        }

        if (rc != 0)
        {
            status = PSA_ERROR_DATA_INVALID;
            goto cleanup;
        }
    }

    // 3. Authentication
    rc = PolyMacCalc(polyKey, aad, aad_len, pCipherData, length, polyMac, true);
    if (rc != 0)
    {
        status = PSA_ERROR_DATA_INVALID;
        goto cleanup;
    }

    CC_PalMemCopy(tag, polyMac, sizeof(polyMac));

    if (direction == CRYPTO_DIRECTION_DECRYPT)
    {
        if (context.cryptoKey == USER_KEY)
        {
            rc = chacha20_poly1305_crypt((uint8_t *)context.keyBuf,
                                         nonce,
                                         1,
                                         length,
                                         input,
                                         output);
        }
        else
        {
            /* TODO: shadow_crypt */
            status = PSA_ERROR_DATA_INVALID;
            goto cleanup;
        }

        if (rc != 0)
        {
            status = PSA_ERROR_DATA_INVALID;
            goto cleanup;
        }
    }
cleanup:
    chacha20_poly1305_context_free(&context);

    if (rc == 0)
    {
        status = PSA_SUCCESS;

        if (direction == CRYPTO_DIRECTION_ENCRYPT)
        {
            /*
             * Since tag must be 16, we hardcode it.
             * The tag is appended to the ciphertext and the length is expected to be the combined effort.
             */
            *output_length = length + 16;
        }
        else
        {
            /* The plaintext is only the length of the decrypted ciphertext, no tag included. */
            *output_length = length;
        }
    }
    else if (output != NULL)
    {
        /*
         * If the output is not NULL and the rc was not 0, something bad happened.
         * We clear the output, and the status should have been set to non-success.
         */
        CC_PalMemSetZero(output, length);
    }

    return status;
}

/* TODO: Figure out best strategy for cc310 vs cc312 */
psa_status_t cc3xx_psa_aead_encrypt_chacha20_poly1305(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    psa_algorithm_t alg,
    const uint8_t *nonce, size_t nonce_length,
    const uint8_t *additional_data, size_t additional_data_length,
    const uint8_t *plaintext, size_t plaintext_length,
    uint8_t *ciphertext, size_t ciphertext_size, size_t *ciphertext_length)
{
    psa_status_t status = PSA_ERROR_NOT_SUPPORTED;

    /*
     * The tag should be directly behind the ciphertext,
     * and the ciphertext is as long as the plaintext input.
     */
    uint8_t *tag = ciphertext + plaintext_length;

    status = chacha20_poly1305_crypt_and_tag(
        CRYPTO_DIRECTION_ENCRYPT,
        key_buffer,
        key_buffer_size,
        plaintext_length,
        nonce,
        additional_data,
        additional_data_length,
        plaintext,
        ciphertext,
        ciphertext_length,
        tag);
    return status;
}

psa_status_t cc3xx_psa_aead_decrypt_chacha20_poly1305(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    psa_algorithm_t alg,
    const uint8_t *nonce, size_t nonce_length,
    const uint8_t *additional_data, size_t additional_data_length,
    const uint8_t *ciphertext, size_t ciphertext_length,
    uint8_t *plaintext, size_t plaintext_size, size_t *plaintext_length)
{
    psa_status_t status = PSA_ERROR_NOT_SUPPORTED;

    uint8_t local_tag_buffer[PSA_AEAD_TAG_MAX_SIZE];

    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_bits_t key_bits = psa_get_key_bits(attributes);
    psa_algorithm_t key_alg = psa_get_key_algorithm(attributes);

    size_t tag_length = PSA_AEAD_TAG_LENGTH(key_type, key_bits, key_alg);

    size_t ciphertext_length_without_tag = ciphertext_length - tag_length;
    const uint8_t *tag = ciphertext + ciphertext_length_without_tag;

    CC_PalMemCopy(local_tag_buffer, tag, tag_length);

    status = chacha20_poly1305_crypt_and_tag(
        CRYPTO_DIRECTION_DECRYPT,
        key_buffer,
        key_buffer_size,
        ciphertext_length_without_tag,
        nonce,
        additional_data,
        additional_data_length,
        ciphertext,
        plaintext,
        plaintext_length,
        local_tag_buffer);

    /* Check tag in "constant-time" */
    int diff, i;
    for (diff = 0, i = 0; i < sizeof(tag_length); i++)
        diff |= tag[i] ^ local_tag_buffer[i];

    if (diff != 0)
    {
        /* TODO: Do we really want to zeroize the entire userbuffer, not the affected parts? */
        CC_PalMemSetZero(plaintext, plaintext_size);
        return (PSA_ERROR_INVALID_SIGNATURE);
    }

    return status;
}
