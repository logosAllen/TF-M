/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** @file cc3xx_crypto_primitives.h
 *
 * This file contains the declaration of public types associated
 * to the CC3XX driver
 *
 */

#ifndef __CC3XX_CRYPTO_PRIMITIVES_H__
#define __CC3XX_CRYPTO_PRIMITIVES_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Make the private structure names visible to the code that includes
 * this public interface header
 */
struct cc3xx_hash_operation_s;
struct cc3xx_cipher_operation_s;
struct cc3xx_mac_operation_s;
struct cc3xx_aead_operation_s;
struct cc3xx_random_context_s;

/*! @typedef cc3xx_hash_operation_t
 *
 * @brief A concise way to refer to \ref cc3xx_hash_operation_s
 *
 */
typedef struct cc3xx_hash_operation_s cc3xx_hash_operation_t;

/*! @typedef cc3xx_cipher_operation_t
 *
 * @brief A concise way to refer to \ref cc3xx_cipher_operation_s
 *
 */
typedef struct cc3xx_cipher_operation_s cc3xx_cipher_operation_t;

/*! @typedef cc3xx_mac_operation_t
 *
 * @brief A concise way to refer to \ref cc3xx_mac_operation_s
 *
 */
typedef struct cc3xx_mac_operation_s cc3xx_mac_operation_t;

/*! @typedef cc3xx_aead_operation_t
 *
 * @brief A AEAD operation is completely described by the underlying
 *        cipher operation object, i.e. it acts as an alias
 *
 */
typedef struct cc3xx_cipher_operation_s cc3xx_aead_operation_t;

/*! @typedef cc3xx_random_context_t
 *
 * @brief A concise way to refer to \ref cc3xx_random_context_s
 *
 */
typedef struct cc3xx_random_context_s cc3xx_random_context_t;

#ifdef __cplusplus
}
#endif

#endif /* __CC3XX_CRYPTO_PRIMITIVES_H__ */
