/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_MBEDCRYPTO_CHECK_CONFIG_H__
#define __TFM_MBEDCRYPTO_CHECK_CONFIG_H__

#if defined(MBEDTLS_CONFIG_FILE)
#include MBEDTLS_CONFIG_FILE
#endif

#if defined(MBEDTLS_USER_CONFIG_FILE)
#include MBEDTLS_USER_CONFIG_FILE
#endif

#if defined(TFM_PARTITION_PROTECTED_STORAGE) && defined(PS_ENCRYPTION)
#if defined(PS_CRYPTO_AEAD_GCM) && !defined(MBEDTLS_GCM_C)
#error "PS_CRYPTO_AEAD_ALG uses GCM, but MBEDTLS_GCM_C is not defined!"
#endif

#if defined(PS_CRYPTO_AEAD_CCM) && !defined(MBEDTLS_CCM_C)
#error "PS_CRYPTO_AEAD_ALG uses CCM, but MBEDTLS_CCM_C is not defined!"
#endif
#endif /* TFM_PARTITION_PROTECTED_STORAGE && PS_ENCRYPTION */

#if !defined(TFM_CRYPTO_RNG_MODULE_DISABLED) &&                               \
    !(defined(MBEDTLS_CTR_DRBG_C) || defined(MBEDTLS_HMAC_DRBG_C) ||          \
      defined(MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG))
#error "TFM_CRYPTO_RNG_MODULE enables, but not all prerequisites (missing RNG)!"
#endif

#if !defined(TFM_CRYPTO_AEAD_MODULE_DISABLED) &&                              \
    !(defined(MBEDTLS_CCM_C) || defined(MBEDTLS_GCM_C) ||                     \
      defined(MBEDTLS_CHACHAPOLY_C))
#error "TFM_CRYPTO_AEAD_MODULE enables, but not all prerequisites (missing AEAD algorithms)!"
#endif

#if !defined(TFM_CRYPTO_MAC_MODULE_DISABLED) &&                               \
    !(defined(MBEDTLS_CMAC_C) || defined(MBEDTLS_HKDF_C) ||                   \
      defined(MBEDTLS_MD_C))
#error "TFM_CRYPTO_MAC_MODULE enables, but not all prerequisites (missing MAC algorithms)!"
#endif

#if !defined(TFM_CRYPTO_HASH_MODULE_DISABLED) &&                              \
    !(defined(MBEDTLS_MD5_C) || defined(MBEDTLS_RIPEMD160_C) ||               \
      defined(MBEDTLS_SHA1_C) || defined(MBEDTLS_SHA224_C) ||                 \
      defined(MBEDTLS_SHA256_C) || defined(MBEDTLS_SHA384_C) ||               \
      defined(MBEDTLS_SHA512_C))
#error "TFM_CRYPTO_HASH_MODULE enables, but not all prerequisites (missing HASH algorithms)!"
#endif

#if !defined(TFM_CRYPTO_CIPHER_MODULE_DISABLED) &&                            \
    !(defined(MBEDTLS_CHACHA20_C) || defined(MBEDTLS_CIPHER_MODE_CTR) ||      \
      defined(MBEDTLS_CIPHER_MODE_CFB) || defined(MBEDTLS_CIPHER_MODE_OFB) || \
      defined(MBEDTLS_CIPHER_MODE_XTS) || defined(MBEDTLS_AES_C) ||           \
      defined(MBEDTLS_DES_C) || defined(MBEDTLS_CAMELLIA_C) ||                \
      defined(MBEDTLS_CIPHER_MODE_CBC))
#error "TFM_CRYPTO_CIPHER_MODULE enables, but not all prerequisites (missing CIPHER algorithms)!"
#endif

#if !defined(TFM_CRYPTO_ASYM_SIGN_MODULE_DISABLED) &&                         \
    !((defined(MBEDTLS_RSA_C) && (defined(MBEDTLS_PKCS1_V15)||                \
       defined(MBEDTLS_PKCS1_V21))) || defined(MBEDTLS_ECDSA_C) ||            \
       defined(MBEDTLS_ECDSA_DETERMINISTIC))
#error "TFM_CRYPTO_ASYM_SIGN_MODULE enables, but not all prerequisites (missing asymmetric sign algorithms)!"
#endif

#if !defined(TFM_CRYPTO_ASYM_ENCRYPT_MODULE_DISABLED) &&                      \
    !(defined(MBEDTLS_RSA_C) && (defined(MBEDTLS_PKCS1_V15) ||                \
      defined(MBEDTLS_PKCS1_V21)))
#error "TFM_CRYPTO_ASYM_ENCRYPT_MODULE enables, but not all prerequisites (missing asymmetric encryption algorithms)!"
#endif

#endif /* __TFM_MBEDCRYPTO_CHECK_CONFIG_H__ */
