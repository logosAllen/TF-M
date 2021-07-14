/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "include/cc3xx_internal_aes.h"

#include "cc_pal_types.h"
#include "cc_pal_mem.h"
#include "cc_pal_abort.h"
#include "aes_driver.h"

void cc3xx_aes_init(cc3xx_aes_context_t *ctx)
{
    AesContext_t *aesCtx = NULL;

    if (NULL == ctx)
    {
        CC_PalAbort("ctx cannot be NULL");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    aesCtx = (AesContext_t *)ctx;

    aesCtx->padType            = CRYPTO_PADDING_NONE;
    aesCtx->dataBlockType      = FIRST_BLOCK;
    aesCtx->inputDataAddrType  = DLLI_ADDR;
    aesCtx->outputDataAddrType = DLLI_ADDR;

    return PSA_SUCCESS;
}

void cc3xx_aes_free(cc3xx_aes_context_t *ctx)
{
    if (NULL == ctx)
    {
        CC_PAL_LOG_ERR("ctx cannot be NULL\n");
        return;
    }
    CC_PalMemSet(ctx, 0, sizeof(cc3xx_aes_context_t));
}

psa_status_t aes_setkey(
        cc3xx_aes_context_t *ctx,
        const uint8_t *key,
        size_t key_bits,
        cryptoDirection_t direction)
{
    AesContext_t *aesCtx = NULL;

    if (NULL == ctx)
    {
        CC_PAL_LOG_ERR("ctx cannot be NULL\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (NULL == key)
    {
        CC_PAL_LOG_ERR("key cannot be NULL\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    aesCtx = (AesContext_t *)ctx;
    aesCtx->dir = direction;
    aesCtx->cryptoKey = USER_KEY;

    switch (key_bits) {
        case 128:
            aesCtx->keySizeId = KEY_SIZE_128_BIT;
            break;
        case 192:
            aesCtx->keySizeId = KEY_SIZE_192_BIT;
            break;
        case 256:
            aesCtx->keySizeId = KEY_SIZE_256_BIT;
            break;
        default:
            CC_PAL_LOG_ERR("key_bits (%d) not supported\n", key_bits);
            return PSA_ERROR_INVALID_ARGUMENT;
    }

    CC_PalMemCopy(aesCtx->keyBuf, key, key_bits/8);

    return PSA_SUCCESS;
}

psa_status_t cc3xx_aes_setkey_enc(
        cc3xx_aes_context_t *ctx,
        const uint8_t *key,
        size_t key_bits)
{
    return aes_setkey(ctx, key, key_bits, CRYPTO_DIRECTION_ENCRYPT);
}

psa_status_t cc3xx_aes_setkey_dec(
        cc3xx_aes_context_t *ctx,
        const uint8_t *key,
        size_t key_bits)
{
    return aes_setkey(ctx, key, key_bits, CRYPTO_DIRECTION_DECRYPT);
}

#if CC3XX_HAS_ALG_CBC
psa_status_t cc3xx_aes_crypt_cbc(
        cc3xx_aes_context_t *ctx,
        psa_encrypt_or_decrypt_t cipher_operation,
        size_t length,
        uint8_t iv[16],
        const uint8_t *input,
        uint8_t *output)
{
    AesContext_t *aesCtx = NULL;
    drvError_t drvRet;
    CCBuffInfo_t inBuffInfo;
    CCBuffInfo_t outBuffInfo;

    if (0 == length)
    {
        return PSA_SUCCESS;
    }

    if (NULL == ctx || NULL == input || NULL == output || NULL == iv)
    {
        CC_PAL_LOG_ERR("Null pointer exception\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (PSA_CRYPTO_DRIVER_ENCRYPT != cipher_operation &&
        PSA_CRYPTO_DRIVER_DECRYPT != cipher_operation)
    {
        CC_PAL_LOG_ERR("Mode %d is not supported\n", cipher_operation);
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (length % AES_BLOCK_SIZE)
    {
        CC_PAL_LOG_ERR("Length not a multiple of the block size %d\n",
                       AES_BLOCK_SIZE);
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    aesCtx = (AesContext_t *)ctx;

    if (((PSA_CRYPTO_DRIVER_ENCRYPT == cipher_operation) &&
         (CRYPTO_DIRECTION_ENCRYPT  != aesCtx->dir))     ||
        ((PSA_CRYPTO_DRIVER_DECRYPT == cipher_operation) &&
         (CRYPTO_DIRECTION_DECRYPT  != aesCtx->dir)))
    {
        CC_PAL_LOG_ERR("Key %d & cipher operation %d mismatch:\n",
                       cipher_operation, aesCtx->dir);
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    aesCtx->mode = CIPHER_CBC;

    CC_PalMemCopy(aesCtx->ivBuf, iv, AES_IV_SIZE);

    drvRet = SetDataBuffersInfo( input, length, &inBuffInfo,
                                output, length, &outBuffInfo );
    if (drvRet != 0) {
         CC_PAL_LOG_ERR("Bad i/o buffers\n");
         return PSA_ERROR_INVALID_ARGUMENT;
    }

    drvRet = ProcessAesDrv(aesCtx, &inBuffInfo, &outBuffInfo, length);

    if (drvRet != AES_DRV_OK)
    {
        CC_PAL_LOG_ERR("cc3xx_aes_crypt_cbc failed: %d\n", drvRet);
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    CC_PalMemCopy(iv, aesCtx->ivBuf, AES_IV_SIZE);

    return PSA_SUCCESS;
}
#endif /* CC3XX_HAS_ALG_CBC */

#if CC3XX_HAS_ALG_CTR
psa_status_t cc3xx_aes_crypt_ctr(
        cc3xx_aes_context_t *ctx,
        size_t length,
        const size_t *iv_off,
        uint8_t iv[16],
        const uint8_t *input,
        uint8_t *output)
{
    AesContext_t *aesCtx = NULL;
    drvError_t drvRet;
    CCBuffInfo_t inBuffInfo;
    CCBuffInfo_t outBuffInfo;

    if (0 == length)
    {
        return (0);
    }

    if (NULL == ctx || NULL == iv || NULL == input || NULL == output)
    {
        CC_PAL_LOG_ERR("Null pointer exception\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if ((iv_off != NULL) && (*iv_off != 0))
    {
        CC_PAL_LOG_ERR("offset != 0 not supported\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    aesCtx = (AesContext_t *)ctx;

    aesCtx->mode = CIPHER_CTR;

    CC_PalMemCopy(aesCtx->ivBuf, iv, AES_BLOCK_SIZE);

    drvRet = SetDataBuffersInfo( input, length, &inBuffInfo,
                                 output, length, &outBuffInfo );
    if (drvRet != 0) {
        CC_PAL_LOG_ERR("Bad i/o buffers\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    drvRet = ProcessAesDrv(aesCtx, &inBuffInfo, &outBuffInfo, length);

    if (drvRet != AES_DRV_OK)
    {
        CC_PAL_LOG_ERR("cc3xx_aes_crypt_ctr failed: %d\n", drvRet);
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    CC_PalMemCopy(iv, aesCtx->ivBuf, AES_BLOCK_SIZE);

    return PSA_SUCCESS;
}
#endif /* CC3XX_HAS_ALG_CTR */
