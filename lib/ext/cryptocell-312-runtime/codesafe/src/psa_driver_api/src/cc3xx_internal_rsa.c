/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_internal_rsa.h"
#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_internal_hash_util.h"
#include "cc3xx_psa_asymmetric_signature.h"
#include "cc_rsa_build.h"
#include "cc_rsa_error.h"
#include "cc_rsa_schemes.h"
// TODO define random function

psa_status_t cc3xx_internal_rsa_encrypt(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_buffer_size, psa_algorithm_t alg, const uint8_t *input,
    size_t input_length, const uint8_t *label, size_t label_len,
    uint8_t *output, size_t output_size, size_t *output_length)
{
    // TODO do smthg with attributes

    CCError_t error = CC_OK;
    CCRsaUserPubKey_t *pUserPubKey = NULL;
    CCRsaPrimeData_t *pPrimeData = NULL;
    CCRndContext_t rndContext;
    CCRndContext_t *pRndContext = &rndContext;
    CCRsaHashOpMode_t hashOpMode = CC_RSA_HASH_OpModeLast;

    /* TODO: Enable support for randomness in schemes below if possible */
    int (*f_rng)(void *, unsigned char *, size_t) = NULL;
    void *p_rng = NULL;

    // TODO Change to correct pointer and functions
    pRndContext->rndState = p_rng;
    if ((error = CC_RndSetGenerateVectorFunc(pRndContext, f_rng)) != CC_OK) {
        goto cleanup;
    }

    pUserPubKey =
        (CCRsaUserPubKey_t *)CC_PalMemMallocPlat(sizeof(CCRsaUserPubKey_t));
    if (pUserPubKey == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto cleanup;
    }
    error = cc3xx_rsa_psa_pub_to_cc_pub(key_buffer, key_buffer_size,
                                        pUserPubKey);
    if (error != CC_SUCCESS) {
        goto cleanup;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hashOpMode);

    pPrimeData =
        (CCRsaPrimeData_t *)CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (pPrimeData == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto cleanup;
    }

    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        error = CC_RsaOaepEncrypt(pRndContext, pUserPubKey, pPrimeData,
                                  hashOpMode, (unsigned char *)label, label_len,
                                  CC_PKCS1_MGF1, (unsigned char *)input,
                                  input_length, output);
    } else if (alg == PSA_ALG_RSA_PKCS1V15_CRYPT) {
        error = CC_RsaPkcs1V15Encrypt(pRndContext, pUserPubKey,
                                      pPrimeData, (unsigned char *)input,
                                      input_length, (unsigned char *)output);
    } else {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (error == CC_OK) {
        *output_length = output_size;
    }

cleanup:
    if (error != CC_OK) {
        CC_PalMemSetZero(output, *output_length);
    }

    CC_PalMemSetZero(pUserPubKey, sizeof(CCRsaUserPubKey_t));
    CC_PalMemSetZero(pPrimeData, sizeof(CCRsaPrimeData_t));
    CC_PalMemFree(pPrimeData);
    CC_PalMemFree(pUserPubKey);

    return cc3xx_rsa_cc_error_to_psa_error(error);
}

psa_status_t cc3xx_internal_rsa_decrypt(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_buffer_size, psa_algorithm_t alg, const uint8_t *input,
    size_t input_length, const uint8_t *label, size_t label_length,
    uint8_t *output, size_t output_size, size_t *output_length)
{
    CCError_t error = CC_OK;
    CCRsaUserPrivKey_t *pUserPrivKey = NULL;
    CCRsaPrimeData_t *pPrimeData = NULL;
    CCRsaHashOpMode_t hashOpMode = CC_RSA_HASH_OpModeLast;

    pUserPrivKey =
        (CCRsaUserPrivKey_t *)CC_PalMemMallocPlat(sizeof(CCRsaUserPrivKey_t));
    if (pUserPrivKey == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto cleanup;
    }
    error = cc3xx_rsa_psa_priv_to_cc_priv(key_buffer, key_buffer_size,
                                          pUserPrivKey);

    psa_hash_mode_to_cc_hash_mode(alg, false, &hashOpMode);

    pPrimeData =
        (CCRsaPrimeData_t *)CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (pPrimeData == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto cleanup;
    }

    *output_length = output_size;
    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        error = CC_RsaOaepDecrypt(pUserPrivKey, pPrimeData, hashOpMode,
                                  (unsigned char *)label, label_length,
                                  CC_PKCS1_MGF1, (unsigned char *)input,
                                  input_length, output, output_length);
    } else if (alg == PSA_ALG_RSA_PKCS1V15_CRYPT) {
        error = CC_RsaPkcs1V15Decrypt(pUserPrivKey, pPrimeData,
                                      (unsigned char *)input, input_length,
                                      output, output_length);
    } else {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (error != CC_OK) {
        goto cleanup;
    }

    if (*output_length > output_size) {
        error = CC_RSA_15_ERROR_IN_DECRYPTED_DATA_SIZE;
        goto cleanup;
    }

cleanup:
    if (error != CC_OK) {
        CC_PalMemSetZero(output, *output_length);
    }
    CC_PalMemSetZero(pUserPrivKey, sizeof(CCRsaUserPrivKey_t));
    CC_PalMemSetZero(pPrimeData, sizeof(CCRsaPrimeData_t));
    CC_PalMemFree(pPrimeData);
    CC_PalMemFree(pUserPrivKey);

    return cc3xx_rsa_cc_error_to_psa_error(error);
}
