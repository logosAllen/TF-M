/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_psa_asymmetric_encryption.h"
#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_internal_hash_util.h"
#include "cc3xx_internal_drbg_util.h"
#include "cc_pal_mem.h"
#include "cc_rsa_build.h"
#include "cc_rsa_error.h"
#include "cc_rsa_schemes.h"

static psa_status_t cc3xx_internal_rsa_encrypt(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_buffer_size, psa_algorithm_t alg, const uint8_t *input,
    size_t input_length, const uint8_t *label, size_t label_len,
    uint8_t *output, size_t output_size, size_t *output_length)
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    psa_key_type_t key_type = psa_get_key_type(attributes);
    CCError_t error = CC_FATAL_ERROR;
    CCRsaUserPubKey_t *pUserPubKey = NULL;
    CCRsaPrimeData_t *pPrimeData = NULL;
    CCRndContext_t rndContext;
    CCRndContext_t *pRndContext = &rndContext;
    CCRsaHashOpMode_t hashOpMode = CC_RSA_HASH_OpModeLast;

    status = cc3xx_ctr_drbg_get_ctx(pRndContext);
    if (status != PSA_SUCCESS) {
        return status;
    }

    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        status = cc3xx_psa_hash_mode_to_cc_hash_mode(alg, true, &hashOpMode);
        if (status != PSA_SUCCESS) {
            return status;
        }
    }

    pUserPubKey =
        (CCRsaUserPubKey_t *)CC_PalMemMallocPlat(sizeof(CCRsaUserPubKey_t));
    if (pUserPubKey == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto end;
    }

    pPrimeData = CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (pPrimeData == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        CC_PalMemFree(pUserPubKey);
        goto end;
    }

    if (PSA_KEY_TYPE_IS_KEY_PAIR(key_type)) {
        error = cc3xx_rsa_psa_priv_to_cc_pub(key_buffer,
                                             key_buffer_size,
                                             pUserPubKey);
    } else {
        error = cc3xx_rsa_psa_pub_to_cc_pub(key_buffer,
                                            key_buffer_size,
                                            pUserPubKey);
    }

    if (error != CC_OK) {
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
        *output_length =  PSA_BITS_TO_BYTES(((CCRsaPubKey_t *)pUserPubKey->PublicKeyDbBuff)->nSizeInBits);
    }

cleanup:
    if (error != CC_OK) {
        CC_PalMemSetZero(output, *output_length);
    }

    CC_PalMemSetZero(pUserPubKey, sizeof(CCRsaUserPubKey_t));
    CC_PalMemSetZero(pPrimeData, sizeof(CCRsaPrimeData_t));
    CC_PalMemFree(pPrimeData);
    CC_PalMemFree(pUserPubKey);

end:
    return cc3xx_rsa_cc_error_to_psa_error(error);
}

static psa_status_t cc3xx_internal_rsa_decrypt(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_buffer_size, psa_algorithm_t alg, const uint8_t *input,
    size_t input_length, const uint8_t *label, size_t label_length,
    uint8_t *output, size_t output_size, size_t *output_length)
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;
    CCError_t error = CC_FATAL_ERROR;
    CCRsaUserPrivKey_t *pUserPrivKey = NULL;
    CCRsaPrimeData_t *pPrimeData = NULL;
    CCRsaHashOpMode_t hashOpMode = CC_RSA_HASH_OpModeLast;

    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        status = cc3xx_psa_hash_mode_to_cc_hash_mode(alg, true, &hashOpMode);
        if (status != PSA_SUCCESS) {
            return status;
        }
    }

    pUserPrivKey = CC_PalMemMallocPlat(sizeof(CCRsaUserPrivKey_t));
    if (pUserPrivKey == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        goto end;
    }

    pPrimeData = CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (pPrimeData == NULL) {
        error = CC_OUT_OF_RESOURCE_ERROR;
        CC_PalMemFree(pUserPrivKey);
        goto end;
    }


    error = cc3xx_rsa_psa_priv_to_cc_priv(key_buffer, key_buffer_size,
                                          pUserPrivKey);
    if (error != CC_OK) {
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

end:
    return cc3xx_rsa_cc_error_to_psa_error(error);
}

psa_status_t cc3xx_asymmetric_encrypt(const psa_key_attributes_t *attributes,
                                      const uint8_t *key_buffer,
                                      size_t key_buffer_size,
                                      psa_algorithm_t alg,
                                      const uint8_t *input,
                                      size_t input_length,
                                      const uint8_t *salt, size_t salt_length,
                                      uint8_t *output, size_t output_size,
                                      size_t *output_length)
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;

    if ((alg == PSA_ALG_RSA_PKCS1V15_CRYPT) || PSA_ALG_IS_RSA_OAEP(alg)) {
        status = cc3xx_internal_rsa_encrypt(
            attributes, key_buffer, key_buffer_size, alg, input, input_length,
            salt, salt_length, output, output_size, output_length);
    } else {
        status = PSA_ERROR_NOT_SUPPORTED;
    }

    return status;
}

psa_status_t cc3xx_asymmetric_decrypt(const psa_key_attributes_t *attributes,
                                      const uint8_t *key_buffer,
                                      size_t key_buffer_size,
                                      psa_algorithm_t alg,
                                      const uint8_t *input,
                                      size_t input_length,
                                      const uint8_t *salt, size_t salt_length,
                                      uint8_t *output, size_t output_size,
                                      size_t *output_length)
{
    psa_status_t status = PSA_ERROR_CORRUPTION_DETECTED;

    *output_length = 0;

    if (alg == PSA_ALG_RSA_PKCS1V15_CRYPT || PSA_ALG_IS_RSA_OAEP(alg)) {
        status = cc3xx_internal_rsa_decrypt(
            attributes, key_buffer, key_buffer_size, alg, input, input_length,
            salt, salt_length, output, output_size, output_length);
    } else {
        status = PSA_ERROR_NOT_SUPPORTED;
    }

    return status;
}
