/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_AEAD_H
#define CC3XX_AEAD_H

#include <psa/crypto.h>

#include "cc3xx_crypto_primitives.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Set the key for a multipart authenticated encryption operation.
 *
 * \param operation         The operation object to set up.
 * \param attributes        The attributes of the key to be set.
 * \param key_buffer        The buffer containing the key material.
 * \param key_buffer_size   Size of \p key_buffer in bytes.
 * \param alg               The AEAD algorithm
 *                          (#PSA_ALG_IS_AEAD(\p alg) must be true).
 *
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_BAD_STATE
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_encrypt_setup(
        cc3xx_aead_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key_buffer, size_t key_buffer_size,
        psa_algorithm_t alg);

/*!
 * \brief Set the key for a multipart authenticated decryption operation
 *
 * \param operation         The operation object to set up.
 * \param attributes        The attributes of the key to be set.
 * \param key_buffer        The buffer containing the key material.
 * \param key_buffer_size   Size of \p key_buffer in bytes.
 * \param alg               The AEAD algorithm
 *                          (#PSA_ALG_IS_AEAD(\p alg) must be true).
 *
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_BAD_STATE
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_decrypt_setup(
        cc3xx_aead_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint8_t *key_buffer, size_t key_buffer_size,
        psa_algorithm_t alg);

/*!
 * \brief Set the nonce for an authenticated encryption or decryption operation.
 *
 * \param operation         Active AEAD operation.
 * \param nonce             Buffer containing the nonce to use.
 * \param nonce_length      Size of the nonce in bytes.
 *
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_GENERIC_ERROR
 * \retval #PSA_ERROR_NOT_SUPPORTED
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_DATA_INVALID
 */
psa_status_t cc3xx_aead_set_nonce(
        cc3xx_aead_operation_t *operation,
        const uint8_t *nonce,
        size_t nonce_length);

/*!
 * \brief Declare the lengths of the message and additional data for AEAD
 * 
 * \param operation         Active AEAD operation.
 * \param ad_length         Size of the additional data in bytes.
 * \param plaintext_length  Size of the plaintext to encrypt in bytes.
 * 
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_set_lengths(
        cc3xx_aead_operation_t *operation,
        size_t ad_length,
        size_t plaintext_length);

/*!
 * \brief Pass additional data to an active AEAD operation
 * 
 * \param operation         Active AEAD operation.
 * \param input             Buffer containing the additional data.
 * \param input_length      Size of the input buffer in bytes.
 * 
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 * \retval #PSA_ERROR_DATA_INVALID
 */
psa_status_t cc3xx_aead_update_ad(
        cc3xx_aead_operation_t *operation,
        const uint8_t *input,
        size_t input_length);

/*!
 * \brief Encrypt or decrypt a message fragment in an active AEAD operation.
 * 
 * \param operation         Active AEAD operation.
 * \param input             Buffer containing the message fragment.
 * \param input_length      Size of the input buffer in bytes.
 * \param output            Buffer where the output is to be written.
 * \param output_size       Size of the output buffer in bytes.
 * \param output_length     The number of bytes that make up the output.
 * 
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 * \retval #PSA_ERROR_DATA_INVALID
 */
psa_status_t cc3xx_aead_update(
        cc3xx_aead_operation_t *operation,
        const uint8_t *input,
        size_t input_length,
        uint8_t *output,
        size_t output_size,
        size_t *output_length);

/*!
 * \brief Finish encrypting a message in an AEAD operation.
 * 
 * \param operation         Active AEAD operation.
 * \param ciphertext        Buffer containing the ciphertext.
 * \param ciphertext_size   Size of the ciphertext buffer in bytes.
 * \param ciphertext_length The number of bytes that make up the ciphertext
 * \param tag               Buffer where the tag is to be written.
 * \param tag_size          Size of the tag buffer in bytes.
 * \param tag_length        The number of bytes that make up the tag.
 *
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_finish(
        cc3xx_aead_operation_t *operation,
        uint8_t *ciphertext,
        size_t ciphertext_size,
        size_t *ciphertext_length,
        uint8_t *tag,
        size_t tag_size,
        size_t *tag_length);

/*!
 * \brief Finish decrypting a message in an AEAD operation.
 * 
 * \param operation         Active AEAD operation.
 * \param plaintext         Buffer containing the plaintext.
 * \param plaintext_size    Size of the plaintext buffer in bytes.
 * \param plaintext_length  The number of bytes that make up the plaintext
 * \param tag               Buffer containing the tag
 * \param tag_length        Size of the tag buffer in bytes
 * 
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_INVALID_ARGUMENT
 * \retval #PSA_ERROR_CORRUPTION_DETECTED
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_verify(
        cc3xx_aead_operation_t *operation,
        uint8_t *plaintext,
        size_t plaintext_size,
        size_t *plaintext_length,
        const uint8_t *tag,
        size_t tag_length);
/*!
 * \brief Abort an AEAD operation
 *
 * \param operation         Initialized AEAD operation.
 *
 * \retval #PSA_SUCCESS
 * \retval #PSA_ERROR_NOT_SUPPORTED
 */
psa_status_t cc3xx_aead_abort(cc3xx_aead_operation_t *operation);

psa_status_t cc3xx_aead_encrypt(
        const psa_key_attributes_t *attributes,
        const uint8_t *key_buffer, size_t key_buffer_size,
        psa_algorithm_t alg,
        const uint8_t *nonce, size_t nonce_length,
        const uint8_t *additional_data, size_t additional_data_length,
        const uint8_t *plaintext, size_t plaintext_length, uint8_t *ciphertext,
        size_t ciphertext_size, size_t *ciphertext_length);

psa_status_t cc3xx_aead_decrypt(
        const psa_key_attributes_t *attributes,
        const uint8_t *key_buffer, size_t key_buffer_size,
        psa_algorithm_t alg,
        const uint8_t *nonce, size_t nonce_length,
        const uint8_t *additional_data, size_t additional_data_length,
        const uint8_t *ciphertext, size_t ciphertext_length,
        uint8_t *plaintext, size_t plaintext_size, size_t *plaintext_length);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_AEAD_H */
