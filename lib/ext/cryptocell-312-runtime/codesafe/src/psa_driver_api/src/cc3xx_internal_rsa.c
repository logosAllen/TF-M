/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_internal_rsa.h"
#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_psa_asymetric_signature.h"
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

    CCError_t Error                   = CC_OK;
    CCRsaUserPubKey_t *UserPubKey_ptr = NULL;
    CCRsaPrimeData_t *PrimeData_ptr   = NULL;
    CCRndContext_t rndContext;
    CCRndContext_t *rndContext_ptr = &rndContext;
    CCRsaHashOpMode_t hashOpMode   = CC_RSA_HASH_OpModeLast;

    // TODO Change to correct pointer and functions
    rndContext_ptr->rndState = p_rng;
    if ((Error = CC_RndSetGenerateVectorFunc(rndContext_ptr, f_rng)) != CC_OK) {
        goto Cleanup;
    }

    UserPubKey_ptr =
        (CCRsaUserPubKey_t *)CC_PalMemMallocPlat(sizeof(CCRsaUserPubKey_t));
    if (UserPubKey_ptr == NULL) {
        Error = CC_OUT_OF_RESOURCE_ERROR;
        goto Cleanup;
    }
    Error = cc3xx_rsa_psa_pub_to_cc_pub(key_buffer, key_buffer_size,
                                        UserPubKey_ptr);
    if (Error != CC_SUCCESS) {
        goto Cleanup;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hashOpMode);

    PrimeData_ptr =
        (CCRsaPrimeData_t *)CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (PrimeData_ptr == NULL) {
        Error = CC_OUT_OF_RESOURCE_ERROR;
        goto Cleanup;
    }

    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        Error = CC_RsaOaepEncrypt(rndContext_ptr, UserPubKey_ptr, PrimeData_ptr,
                                  hashOpMode, (unsigned char *)label, label_len,
                                  CC_PKCS1_MGF1, (unsigned char *)input,
                                  input_length, output);
    } else if (alg == PSA_ALG_RSA_PKCS1V15_CRYPT) {
        Error = CC_RsaPkcs1V15Encrypt(rndContext_ptr, UserPubKey_ptr,
                                      PrimeData_ptr, (unsigned char *)input,
                                      input_length, (unsigned char *)output);
    } else {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (Error == CC_OK) {
        *output_length = output_size;
    }

Cleanup:
    if (Error != CC_OK) {
        CC_PalMemSetZero(output, *output_length);
    }

    CC_PalMemSetZero(UserPubKey_ptr, sizeof(CCRsaUserPubKey_t));
    CC_PalMemSetZero(PrimeData_ptr, sizeof(CCRsaPrimeData_t));
    CC_PalMemFree(PrimeData_ptr);
    CC_PalMemFree(UserPubKey_ptr);

    return cc3xx_rsa_cc_error_to_psa_error(Error);
}

psa_status_t cc3xx_internal_rsa_decrypt(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_buffer_size, psa_algorithm_t alg, const uint8_t *input,
    size_t input_length, const uint8_t *label, size_t label_length,
    uint8_t *output, size_t output_size, size_t *output_length)
{
    CCError_t Error                     = CC_OK;
    CCRsaUserPrivKey_t *UserPrivKey_ptr = NULL;
    CCRsaPrimeData_t *PrimeData_ptr     = NULL;
    CCRsaHashOpMode_t hashOpMode        = CC_RSA_HASH_OpModeLast;

    UserPrivKey_ptr =
        (CCRsaUserPrivKey_t *)CC_PalMemMallocPlat(sizeof(CCRsaUserPrivKey_t));
    if (UserPrivKey_ptr == NULL) {
        Error = CC_OUT_OF_RESOURCE_ERROR;
        goto Cleanup;
    }
    Error = cc3xx_rsa_psa_priv_to_cc_priv(key_buffer, key_buffer_size,
                                          UserPrivKey_ptr);

    psa_hash_mode_to_cc_hash_mode(alg, false, &hashOpMode);

    PrimeData_ptr =
        (CCRsaPrimeData_t *)CC_PalMemMallocPlat(sizeof(CCRsaPrimeData_t));
    if (PrimeData_ptr == NULL) {
        Error = CC_OUT_OF_RESOURCE_ERROR;
        goto Cleanup;
    }

    *output_length = output_size;
    if (PSA_ALG_IS_RSA_OAEP(alg)) {
        Error = CC_RsaOaepDecrypt(UserPrivKey_ptr, PrimeData_ptr, hashOpMode,
                                  (unsigned char *)label, label_length,
                                  CC_PKCS1_MGF1, (unsigned char *)input,
                                  input_length, output, output_length);
    } else if (alg == PSA_ALG_RSA_PKCS1V15_CRYPT) {
        Error = CC_RsaPkcs1V15Decrypt(UserPrivKey_ptr, PrimeData_ptr,
                                      (unsigned char *)input, input_length,
                                      output, output_length);
    } else {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (Error != CC_OK) {
        goto Cleanup;
    }

    if (*output_length > output_size) {
        Error = CC_RSA_15_ERROR_IN_DECRYPTED_DATA_SIZE;
        goto Cleanup;
    }

Cleanup:
    if (Error != CC_OK) {
        CC_PalMemSetZero(output, *output_length);
    }
    CC_PalMemSetZero(UserPrivKey_ptr, sizeof(CCRsaUserPrivKey_t));
    CC_PalMemSetZero(PrimeData_ptr, sizeof(CCRsaPrimeData_t));
    CC_PalMemFree(PrimeData_ptr);
    CC_PalMemFree(UserPrivKey_ptr);

    return cc3xx_rsa_cc_error_to_psa_error(Error);
}
