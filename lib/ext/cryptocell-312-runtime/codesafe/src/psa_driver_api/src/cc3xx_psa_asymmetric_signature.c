/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_psa_asymmetric_signature.h"
#include "cc3xx_internal_drbg_util.h"
#include "cc3xx_internal_ecc_util.h"
#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_psa_hash.h"
#include "cc3xx_psa_hmac_drbg.h"
#include "psa/crypto.h"

#include "cc_common.h"
#include "cc_ecc_internal.h"
#include "cc_ecpki_build.h"
#include "cc_ecpki_domain.h"
#include "cc_ecpki_ecdsa.h"
#include "cc_ecpki_error.h"
#include "cc_ecpki_kg.h"
#include "cc_ecpki_local.h"
#include "cc_pal_abort.h"
#include "cc_pal_mem.h"
#include "cc_pal_types.h"
#include "cc_rsa_schemes.h"
#include "cc_rsa_types.h"
#include "ec_wrst.h"
#include "ecp_common.h"

#if defined(MBEDTLS_PLATFORM_C)
#include "mbedtls/platform.h"
#else
#include <stdio.h>
#include <stdlib.h>

#define mbedtls_printf printf
#define mbedtls_calloc calloc
#define mbedtls_free free
#endif

static void psa_hash_mode_to_cc_hash_mode(psa_algorithm_t alg,
                                          bool performHashing, void *hash_mode)
{

    psa_algorithm_t hash_alg = PSA_ALG_SIGN_GET_HASH(alg);

    switch (hash_alg) {

    case PSA_ALG_SHA_1:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode =
                performHashing ? CC_ECPKI_HASH_SHA1_mode
                               : CC_ECPKI_AFTER_HASH_SHA1_mode;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode =
                performHashing ? CC_RSA_HASH_SHA1_mode : CC_RSA_After_SHA1_mode;
        }
        break;

    case PSA_ALG_SHA_224:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode =
                performHashing ? CC_ECPKI_HASH_SHA224_mode
                               : CC_ECPKI_AFTER_HASH_SHA224_mode;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode = performHashing
                                                  ? CC_RSA_HASH_SHA224_mode
                                                  : CC_RSA_After_SHA224_mode;
        }
        break;

    case PSA_ALG_SHA_256:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode =
                performHashing ? CC_ECPKI_HASH_SHA256_mode
                               : CC_ECPKI_AFTER_HASH_SHA256_mode;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode = performHashing
                                                  ? CC_RSA_HASH_SHA256_mode
                                                  : CC_RSA_After_SHA256_mode;
        }
        break;

    case PSA_ALG_SHA_384:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode =
                performHashing ? CC_ECPKI_HASH_SHA384_mode
                               : CC_ECPKI_AFTER_HASH_SHA384_mode;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode = performHashing
                                                  ? CC_RSA_HASH_SHA384_mode
                                                  : CC_RSA_After_SHA384_mode;
        }
        break;

    case PSA_ALG_SHA_512:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode =
                performHashing ? CC_ECPKI_HASH_SHA512_mode
                               : CC_ECPKI_AFTER_HASH_SHA512_mode;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode = performHashing
                                                  ? CC_RSA_HASH_SHA512_mode
                                                  : CC_RSA_After_SHA512_mode;
        }
        break;

    default:

        if (PSA_ALG_IS_ECDSA(alg)) {
            *(CCEcpkiHashOpMode_t *)hash_mode = CC_ECPKI_HASH_OpModeLast;
        } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
                   PSA_ALG_IS_RSA_PSS(alg)) {
            *(CCRsaHashOpMode_t *)hash_mode = CC_RSA_HASH_OpModeLast;
        }
        break;
    }
}

psa_status_t cc3xx_internal_ecdsa_verify_hash(
    const psa_key_attributes_t *attributes, const uint8_t *key,
    size_t key_length, psa_algorithm_t alg, const uint8_t *hash,
    size_t hash_length, const uint8_t *signature, size_t signature_length)
{

    CCEcpkiHashOpMode_t hash_mode;
    CCEcdsaVerifyUserContext_t pVerifyUserContext;
    CCEcpkiUserPublKey_t pUserPublKey;
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    CCEcpkiDomainID_t domainId;
    const CCEcpkiDomain_t *pDomain;
    CCEcpkiBuildTempData_t temp_data;
    psa_status_t err = PSA_ERROR_CORRUPTION_DETECTED;
    CCError_t cc_err;

    err = cc3xx_ecc_psa_domain_to_cc_domain(key_type, key_bits, &domainId);
    if (err != PSA_SUCCESS) {
        CC_PAL_LOG_ERR("Error - curve is not supported\n");
        return err;
    }

    pDomain = CC_EcpkiGetEcDomain(domainId);
    if (NULL == pDomain) {
        CC_PAL_LOG_ERR("Error - domain id %d is not supported\n", domainId);
        return PSA_ERROR_NOT_SUPPORTED;
    }

    // TODO: From here the code is only applicable to weistrass keys, add
    // conditional when other curves are ready
    cc_err = CC_EcpkiPublKeyBuildAndCheck(pDomain, (uint8_t *)key, key_length,
                                          ECpublKeyFullCheck, &pUserPublKey,
                                          &temp_data);
    err = cc3xx_ecc_cc_error_to_psa_error(cc_err);

    if (err != PSA_SUCCESS) {
        CC_PAL_LOG_ERR(
            "Error - building public key failed with return code 0x%08x\n",
            cc_err);
        return err;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hash_mode);

    cc_err = CC_EcdsaVerify(&pVerifyUserContext, &pUserPublKey, hash_mode,
                            (uint8_t *)signature, signature_length,
                            (uint8_t *)hash, hash_length);
    err = cc3xx_ecc_cc_error_to_psa_error(cc_err);

    if (err != PSA_SUCCESS) {
        CC_PAL_LOG_ERR(
            "Error - ecdsa signacture verification failed with return "
            "code 0x%08x\n",
            cc_err);
        return err;
    }

    return err;
}

psa_status_t
cc3xx_internal_ecdsa_sign_hash(const psa_key_attributes_t *attributes,
                               const uint8_t *key_buffer, size_t key_length,
                               psa_algorithm_t alg, const uint8_t *hash,
                               size_t hash_length, uint8_t *signature,
                               size_t signature_size, size_t *signature_length)

{

    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    psa_status_t err = PSA_ERROR_CORRUPTION_DETECTED;
    CCError_t cc_err;
    CCEcpkiDomainID_t domainId;
    const CCEcpkiDomain_t *pDomain;
    CCEcdsaSignUserContext_t pSignUserContext;
    EcdsaSignContext_t *pWorkingContext;
    CCEcpkiUserPrivKey_t pUserPrivKey;
    CCRndContext_t rnd_ctx;
    CCEcpkiHashOpMode_t hash_mode;

    /* FUNCTION LOGIC */
    pWorkingContext = (EcdsaSignContext_t *)&pSignUserContext.context_buff;
    CC_PalMemSetZero(pWorkingContext, sizeof(EcdsaSignContext_t));

    psa_hash_mode_to_cc_hash_mode(alg, false, &pWorkingContext->hashMode);

    err = cc3xx_ecc_psa_domain_to_cc_domain(key_type, key_bits, &domainId);
    if (err != PSA_SUCCESS) {
        CC_PAL_LOG_ERR("Error - curve is not supported\n");
        return err;
    }

    pDomain = CC_EcpkiGetEcDomain(domainId);
    if (NULL == pDomain) {
        CC_PAL_LOG_ERR("Error - domain id %d is not supported\n", domainId);
        return PSA_ERROR_NOT_SUPPORTED;
    }

    /* The signature consists of two numbers with each having the length of the
     * private key */
    if (signature_size != (2 * PSA_BITS_TO_BYTES(pDomain->ordSizeInBits))) {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    cc_err =
        CC_EcpkiPrivKeyBuild(pDomain, key_buffer, key_length, &pUserPrivKey);

    err = cc3xx_ecc_cc_error_to_psa_error(cc_err);

    if (err != PSA_SUCCESS) {
        CC_PAL_LOG_ERR("Error building private key with error code %d\n",
                       cc_err);
        goto cleanup;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hash_mode);

    if (PSA_ALG_ECDSA_IS_DETERMINISTIC(alg)) {
        err = cc3xx_hmac_drbg_init_with_params(hash, hash_length, key_buffer,
                                               key_length, pDomain);
        if (err != PSA_SUCCESS) {
            goto cleanup;
        }

        err = cc3xx_hmac_drbg_get_ctx(&rnd_ctx);
    } else {
        err = cc3xx_ctr_drbg_get_ctx(&rnd_ctx);
    }

    if (err != PSA_SUCCESS) {
        goto cleanup;
    }

    *signature_length = signature_size;
    /*****  EcdsaSignFinish  ********/
    cc_err =
        CC_EcdsaSign(&rnd_ctx, &pSignUserContext, &pUserPrivKey, hash_mode,
                     (uint8_t *)hash, hash_length, signature, signature_length);

    err = cc3xx_ecc_cc_error_to_psa_error(cc_err);
    if (err != PSA_SUCCESS) {
        *signature_length = 0;
        CC_PAL_LOG_ERR("Error ecdsa signing with error code %d\n", cc_err);
        goto cleanup;
    }

cleanup:
    return err;
}

psa_status_t cc3xx_internal_rsa_verify_hash(
    const psa_key_attributes_t *attributes, const uint8_t *key_buffer,
    size_t key_length, psa_algorithm_t alg, const uint8_t *hash,
    size_t hash_length, const uint8_t *signature, size_t signature_length)

{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    psa_status_t err = PSA_ERROR_CORRUPTION_DETECTED;
    CCError_t cc_err;

    CCRsaPubUserContext_t *pPubUserContext;
    CCRsaUserPubKey_t *pUserPubKey;
    CCRsaHashOpMode_t hash_mode;

    pPubUserContext = (CCRsaPubUserContext_t *)mbedtls_calloc(
        1, sizeof(CCRsaPubUserContext_t));
    if (pPubUserContext == NULL) {
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    pUserPubKey =
        (CCRsaUserPubKey_t *)mbedtls_calloc(1, sizeof(CCRsaUserPubKey_t));
    if (pUserPubKey == NULL) {
        mbedtls_free(pPubUserContext);
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    cc_err = cc3xx_rsa_psa_pub_to_cc_pub(key_buffer, key_length, pUserPubKey);
    if (cc_err != CC_SUCCESS) {
        err = cc3xx_rsa_cc_error_to_psa_error(cc_err);
        goto cleanup;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hash_mode);

    if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg)) {
        cc_err = CC_RsaPkcs1V15Verify(pPubUserContext, pUserPubKey, hash_mode,
                                      (uint8_t *)hash, hash_length,
                                      (uint8_t *)signature);
    } else if (PSA_ALG_IS_RSA_PSS(alg)) {
        cc_err = CC_RsaPssVerify(pPubUserContext, pUserPubKey, hash_mode,
                                 CC_PKCS1_MGF1, hash_length, (uint8_t *)hash,
                                 hash_length, (uint8_t *)signature);
    }

    err = cc3xx_rsa_cc_error_to_psa_error(cc_err);

cleanup:
    CC_PalMemSetZero(pPubUserContext, sizeof(CCRsaPubUserContext_t));
    CC_PalMemSetZero(pUserPubKey, sizeof(CCRsaUserPubKey_t));
    mbedtls_free(pPubUserContext);
    mbedtls_free(pUserPubKey);
    return err;
}

psa_status_t
cc3xx_internal_rsa_sign_hash(const psa_key_attributes_t *attributes,
                             const uint8_t *key_buffer, size_t key_length,
                             psa_algorithm_t alg, const uint8_t *hash,
                             size_t hash_length, uint8_t *signature,
                             size_t signature_size, size_t *signature_length)

{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    psa_status_t err = PSA_ERROR_CORRUPTION_DETECTED;
    CCError_t cc_err = CC_FATAL_ERROR;

    CCRndContext_t rnd_ctx;
    CCRsaPrivUserContext_t *user_context_ptr;
    CCRsaUserPrivKey_t *user_priv_key_ptr;
    CCRsaHashOpMode_t hash_mode;

    user_priv_key_ptr =
        (CCRsaUserPrivKey_t *)mbedtls_calloc(1, sizeof(CCRsaUserPrivKey_t));
    if (user_priv_key_ptr == NULL) {
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    user_context_ptr = (CCRsaPrivUserContext_t *)mbedtls_calloc(
        1, sizeof(CCRsaPrivUserContext_t));
    if (user_context_ptr == NULL) {
        mbedtls_free(user_priv_key_ptr);
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    cc_err = cc3xx_rsa_psa_priv_to_cc_priv(key_buffer, key_length,
                                           user_priv_key_ptr);
    if (cc_err != CC_SUCCESS) {
        err = cc3xx_rsa_cc_error_to_psa_error(cc_err);
        goto Cleanup;
    }

    psa_hash_mode_to_cc_hash_mode(alg, false, &hash_mode);

    err = cc3xx_ctr_drbg_get_ctx(&rnd_ctx);
    if (err != PSA_SUCCESS) {
        goto Cleanup;
    }

    *signature_length = signature_size;

    if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg)) {
        cc_err =
            CC_RsaPkcs1V15Sign(&rnd_ctx, user_context_ptr, user_priv_key_ptr,
                               hash_mode, (uint8_t *)hash, hash_length,
                               (uint8_t *)signature, signature_length);
    } else if (PSA_ALG_IS_RSA_PSS(alg)) {
        cc_err = CC_RsaPssSign(&rnd_ctx, user_context_ptr, user_priv_key_ptr,
                               hash_mode, CC_PKCS1_MGF1, hash_length,
                               (uint8_t *)hash, hash_length,
                               (uint8_t *)signature, signature_length);
    }

    err = cc3xx_rsa_cc_error_to_psa_error(cc_err);

Cleanup:
    CC_PalMemSetZero(user_priv_key_ptr, sizeof(CCRsaUserPrivKey_t));
    CC_PalMemSetZero(user_context_ptr, sizeof(CCRsaPrivUserContext_t));
    mbedtls_free(user_priv_key_ptr);
    mbedtls_free(user_context_ptr);
    return err;
}

psa_status_t cc3xx_psa_sign_hash(const psa_key_attributes_t *attributes,
                                 const uint8_t *key, size_t key_length,
                                 psa_algorithm_t alg, const uint8_t *input,
                                 size_t input_length, uint8_t *signature,
                                 size_t signature_size,
                                 size_t *signature_length)
{
    psa_status_t ret;
    uint8_t hash[PSA_HASH_MAX_SIZE];
    size_t hash_length;

    if (PSA_ALG_IS_ECDSA(alg) || PSA_ALG_IS_DETERMINISTIC_ECDSA(alg)) {
        return cc3xx_internal_ecdsa_sign_hash(attributes, key, key_length, alg,
                                              input, input_length, signature,
                                              signature_size, signature_length);
    } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) || PSA_ALG_IS_RSA_PSS(alg)) {
        return cc3xx_internal_rsa_sign_hash(attributes, key, key_length, alg,
                                            input, input_length, signature,
                                            signature_size, signature_length);
    }

    return PSA_ERROR_NOT_SUPPORTED;
}

psa_status_t cc3xx_psa_verify_hash(const psa_key_attributes_t *attributes,
                                   const uint8_t *key, size_t key_length,
                                   psa_algorithm_t alg, const uint8_t *hash,
                                   size_t hash_length, const uint8_t *signature,
                                   size_t signature_length)
{
    psa_status_t ret = PSA_ERROR_NOT_SUPPORTED;

    if (PSA_ALG_IS_ECDSA(alg) || PSA_ALG_IS_DETERMINISTIC_ECDSA(alg)) {
        ret = cc3xx_internal_ecdsa_verify_hash(attributes, key, key_length, alg,
                                               hash, hash_length, signature,
                                               signature_length);
    } else if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) || PSA_ALG_IS_RSA_PSS(alg)) {
        ret = cc3xx_internal_rsa_verify_hash(attributes, key, key_length, alg,
                                             hash, hash_length, signature,
                                             signature_length);
    }

    return ret;
}