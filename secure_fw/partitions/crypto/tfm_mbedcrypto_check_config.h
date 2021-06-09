/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_MBEDCRYPTO_CHECK_CONFIG_H__
#define __TFM_MBEDCRYPTO_CHECK_CONFIG_H__

#if defined(TFM_PARTITION_PROTECTED_STORAGE) && defined(PS_ENCRYPTION)
#if defined(PS_CRYPTO_AEAD_GCM) && !defined(MBEDTLS_GCM_C)
#error "PS_CRYPTO_AEAD_ALG uses GCM, but MBEDTLS_GCM_C is not defined!"
#endif

#if defined(PS_CRYPTO_AEAD_CCM) && !defined(MBEDTLS_CCM_C)
#error "PS_CRYPTO_AEAD_ALG uses CCM, but MBEDTLS_CCM_C is not defined!"
#endif
#endif /* TFM_PARTITION_PROTECTED_STORAGE && PS_ENCRYPTION */

#if defined(TFM_CRYPTO_TEST_ALG_CBC) && !defined(MBEDTLS_CIPHER_MODE_CBC)
#error "TFM_CRYPTO_TEST_ALG_CBC uses CBC mode, but MBEDTLS_CIPHER_MODE_CBC is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ALG_CCM) && !defined(MBEDTLS_CCM_C)
#error "TFM_CRYPTO_TEST_ALG_CCM uses CCM mode, but MBEDTLS_CCM_C is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ALG_CFB) && !defined(MBEDTLS_CIPHER_MODE_CFB)
#error "TFM_CRYPTO_TEST_ALG_CFB uses CFB mode, but MBEDTLS_CIPHER_MODE_CFB is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ALG_CTR) && !defined(MBEDTLS_CIPHER_MODE_CTR)
#error "TFM_CRYPTO_TEST_ALG_CTR uses CTR mode, but MBEDTLS_CIPHER_MODE_CTR is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ALG_GCM) && !defined(MBEDTLS_GCM_C)
#error "TFM_CRYPTO_TEST_ALG_GCM uses GCM mode, but MBEDTLS_GCM_C is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ALG_SHA_512) && !defined(MBEDTLS_SHA512_C)
#error "TFM_CRYPTO_TEST_ALG_SHA_512 defined, but MBEDTLS_SHA512_C is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_HKDF) && !defined(MBEDTLS_HKDF_C)
#error "TFM_CRYPTO_TEST_HKDF defined, but MBEDTLS_HKDF_C is not defined!"
#endif

#if defined(TFM_CRYPTO_TEST_ECDH) && !defined(MBEDTLS_ECDH_C)
#error "TFM_CRYPTO_TEST_ECDH defined, but MBEDTLS_ECDH_C is not defined!"
#endif

#endif /* __TFM_MBEDCRYPTO_CHECK_CONFIG_H__ */
