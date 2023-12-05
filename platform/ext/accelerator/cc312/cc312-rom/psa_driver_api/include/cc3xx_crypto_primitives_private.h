/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** @file cc3xx_crypto_primitives_private.h
 *
 * This file contains the definition of public types associated
 * to the CC3XX driver, based on the refactored cc3xx-rom driver
 * only. Once the migration of the PSA driver API is completed,
 * this will be become the only private type definition header
 *
 */

#ifndef __CC3XX_CRYPTO_PRIMITIVES_PRIVATE_H__
#define __CC3XX_CRYPTO_PRIMITIVES_PRIVATE_H__

/* Include the public header first as it contains the typedefs */
#include "cc3xx_crypto_primitives.h"
#include "cc3xx_psa_api_config.h"
#include "psa/crypto.h"

/* Include for the refactored low level driver components */
#include "cc3xx_hash.h"
#include "cc3xx_drbg.h"
#include "cc3xx_hmac.h"
#include "cc3xx_chacha.h"
#include "cc3xx_aes.h"

/* This is required for struct cc3xx_internal_cipher_stream_t */
#include "cc3xx_internal_cipher.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * @struct cc3xx_hash_operation_s
 *
 * @brief A structure holding state information for an Hash operation
 */
struct cc3xx_hash_operation_s {
    struct cc3xx_hash_state_t ctx; /*!< Low-level hash context */
};

/*!
 * @struct cc3xx_random_context_s
 *
 * @brief A structure holding the state information associated to a DRBG
 */
struct cc3xx_random_context_s {
    struct cc3xx_drbg_state_t state; /* State of the generic DRBG interface for CC3XX */
};

/*!
 * \struct cc3xx_mac_operation_s
 *
 * \brief A structure holding state information for a MAC operation
 */
struct cc3xx_mac_operation_s {
    union {
        struct cc3xx_hmac_state_t hmac; /*!< Underlying state of HMAC */
        struct cc3xx_aes_state_t cmac;  /*!< Underlying state of AES configured in CMAC mode */
    };
    psa_algorithm_t alg; /*!< MAC algorithm used in this context */
};

/*!
 * \struct cc3xx_cipher_operation_s
 *
 * \brief A structure holding state information for a Cipher operation
 */
struct cc3xx_cipher_operation_s {
    union {
        struct cc3xx_aes_state_t aes; /*!< Underlying state of AES related cipher modes */
        struct cc3xx_chacha_state_t chacha; /*!< Underlying state of CHACHA related cipher modes */
    };

#if defined(CC3XX_CONFIG_ENABLE_STREAM_CIPHER)
#if defined(PSA_WANT_ALG_STREAM_CIPHER) || defined(PSA_WANT_ALG_CHACHA20_POLY1305)
    struct cc3xx_internal_cipher_stream_t stream; /*!< Holds the keystream if alg is PSA_ALG_STREAM_CIPHER */
#endif /* PSA_WANT_ALG_STREAM_CIPHER || PSA_WANT_ALG_CHACHA20_POLY1305 */
#endif /* CC3XX_CONFIG_ENABLE_STREAM_CIPHER */

#if defined(PSA_WANT_ALG_CBC_PKCS7)
    uint8_t pkcs7_last_block[AES_BLOCK_SIZE]; /*!< In multipart decryption, PKCS#7 needs to cache the last block */
    size_t pkcs7_last_block_size; /*!< Size of data currently held in ::cc3xx_cipher_operation_s.pkcs7_last_block */
#endif /* PSA_WANT_ALG_CBC_PKCS7 */

    psa_algorithm_t alg; /*!< Cipher algorithm used in this context */
    psa_key_type_t key_type; /*!< The key type identifies if it's Chacha or AES */
    size_t key_bits; /*!< Size in bits of the key used on this context */
    size_t last_output_num_bytes; /*!< Number of bytes produced at the time of the last API call */
    bool cipher_is_initialized; /*!< Track if the cipher state has been configured or not yet */
    size_t iv_length; /* Generic IV length passed from the PSA API layer */
};

#ifdef __cplusplus
}
#endif

#endif /* __CC3XX_CRYPTO_PRIMITIVES_PRIVATE_H__ */
