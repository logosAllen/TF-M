/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __CRYPTO_CHECK_CONFIG_H__
#define __CRYPTO_CHECK_CONFIG_H__

#include "config_tfm.h"

/* RNG module config can't be adjusted on PSA_WANT_* requirements
 * because the PSA Crypto subsystem guarantees on booting that a
 * source of entropy with a configured deterministic random number
 * generator are available based on the underlying platform reqs
 */

#if CRYPTO_AEAD_MODULE_ENABLED &&                 \
    (!defined(PSA_WANT_ALG_CCM) && !defined(PSA_WANT_ALG_GCM) && \
     !defined(PSA_WANT_ALG_CHACHA20_POLY1305))
#warning "CRYPTO_AEAD_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_AEAD_MODULE_ENABLED
#define CRYPTO_AEAD_MODULE_ENABLED 0
#endif

#if CRYPTO_MAC_MODULE_ENABLED && \
    (!defined(PSA_WANT_ALG_CMAC) && !defined(PSA_WANT_ALG_HMAC))
#warning "CRYPTO_MAC_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_MAC_MODULE_ENABLED
#define CRYPTO_MAC_MODULE_ENABLED 0
#endif

#if CRYPTO_CIPHER_MODULE_ENABLED && \
    (!defined(PSA_WANT_KEY_TYPE_AES) &&            \
     !defined(PSA_WANT_KEY_TYPE_CHACHA20) &&       \
     !defined(PSA_WANT_ALG_CBC_NO_PADDING) &&      \
     !defined(PSA_WANT_ALG_CBC_PKCS7) &&           \
     !defined(PSA_WANT_ALG_CCM) &&                 \
     !defined(PSA_WANT_ALG_GCM))
#warning "CRYPTO_CIPHER_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_CIPHER_MODULE_ENABLED
#define CRYPTO_CIPHER_MODULE_ENABLED 0
#endif

#if CRYPTO_HASH_MODULE_ENABLED && \
    (!defined(PSA_WANT_ALG_RIPEMD160) &&         \
     !defined(PSA_WANT_ALG_SHA_224) &&           \
     !defined(PSA_WANT_ALG_SHA_256) &&           \
     !defined(PSA_WANT_ALG_SHA_384) &&           \
     !defined(PSA_WANT_ALG_SHA_512))
#warning "CRYPTO_HASH_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_HASH_MODULE_ENABLED
#define CRYPTO_HASH_MODULE_ENABLED 0
#endif

#if CRYPTO_ASYM_SIGN_MODULE_ENABLED && \
    (!defined(PSA_WANT_ALG_RSA_PKCS1V15_SIGN) && \
     !defined(PSA_WANT_ALG_RSA_PSS) && \
     !defined(PSA_WANT_ALG_ECDSA) && \
     !defined(PSA_WANT_ALG_DETERMINISTIC_ECDSA))
#warning "CRYPTO_ASYM_SIGN_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_ASYM_SIGN_MODULE_ENABLED
#define CRYPTO_ASYM_SIGN_MODULE_ENABLED 0
#endif

#if CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED && \
    (!defined(PSA_WANT_ALG_RSA_PKCS1V15_CRYPT) && \
     !defined(PSA_WANT_ALG_RSA_OAEP))
#warning "CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED
#define CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED 0
#endif

#if CRYPTO_KEY_DERIVATION_MODULE_ENABLED && \
    (!defined(PSA_WANT_ALG_HKDF) && \
     !defined(PSA_WANT_ALG_TLS12_PRF) && \
     !defined(PSA_WANT_ALG_TLS12_PSK_TO_MS))
#warning "CRYPTO_KEY_DERIVATION_MODULE_ENABLED has been unset due to no requirements"
#undef CRYPTO_KEY_DERIVATION_MODULE_ENABLED
#define CRYPTO_KEY_DERIVATION_MODULE_ENABLED 0
#endif

#endif /* __CRYPTO_CHECK_CONFIG_H__ */
