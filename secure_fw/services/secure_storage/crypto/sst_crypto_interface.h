/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SST_CRYPTO_INTERFACE_H__
#define __SST_CRYPTO_INTERFACE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "tfm_sst_defs.h"

#define SST_KEY_LEN_BITS  128
#define SST_TAG_LEN_BYTES  16
#define SST_IV_LEN_BYTES   12

#define SST_KEY_LEN_BYTES  16

/* Union containing crypto policy implementations. The ref member provides the
 * reference implementation. Further members can be added to the union to
 * provide alternative implementations.
 */
union sst_crypto_t {
    struct {
        uint8_t tag[SST_TAG_LEN_BYTES]; /*!< MAC value of AEAD object */
        uint8_t iv[SST_IV_LEN_BYTES];   /*!< IV value of AEAD object */
    } ref;
};

/**
 * \brief Initializes the crypto engine.
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_init(void);

#ifdef SST_KEY_DERIVATION
/**
 * \brief Generates the SST key based on SRK (Storage Root Key)
 *        and the SST nonce value stored in the internal flash.
 *
 * \return Returns error code specified in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_generate_sst_key(void);

/**
 * \brief Gets the SST key.
 *
 * \param[in]  key_size  Size of the buffer to store the SST key
 * \param[out] key       Buffer to store the SST key
 *
 * \return Returns error code specified in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_get_sst_key(uint32_t key_size, uint8_t *key);

/**
 * \brief Invalidates the SST key by removing nonce value.
 */
enum psa_sst_err_t sst_crypto_invalidate_sst_key(void);

/**
 * \brief Generates and gets the file encryption key based on the give
 *        information and the SST key.
 *
 * \param[in]  fid         File ID
 * \param[in]  owner_id    ID of the file owner
 * \param[in]  token       Token to be use to generate the object
 *                         key. This parameter can be NULL if there is not token
 *                         to be used.
 * \param[in]  token_size  Size of the token. This parameter can be 0 if there
 *                         is not token to be used.
 * \param[in]  key_size    Size of the buffer to store the key
 * \param[out] key         Buffer to store the generated key
 *
 * \return Returns error code specified in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_get_file_key(uint32_t fid,
                                           int32_t owner_id,
                                           const uint8_t *token,
                                           uint32_t token_size,
                                           uint32_t key_size,
                                           uint8_t *key);
#else
/**
 * \brief Gets a key for specific client id
 *
 * \param[in]  key_len  Key len
 * \param[out] key      Cryptographic key
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_getkey(uint32_t key_len, uint8_t *key);
#endif

/**
 * \brief Sets key for crypto operations
 *
 * \param[in] key_len  Key len
 * \param[in] key      Cryptographic key
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_setkey(uint32_t key_len, const uint8_t *key);

/**
 * \brief Encrypts and tag the given plain text data.
 *
 * \param[in,out] crypto   Pointer to the crypto union
 * \param[in]     add      Starting address of the associated data
 * \param[in]     add_len  Length of the associated data
 * \param[in]     in       Pointer to the input data
 * \param[in]     len      Input and output buffer lengths
 * \param[out]    out      Buffer pointer to store the encrypted data
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_encrypt_and_tag(union sst_crypto_t *crypto,
                                              const uint8_t *add,
                                              uint32_t add_len,
                                              const uint8_t *in,
                                              uint32_t len,
                                              uint8_t *out);

/**
 * \brief Decrypts and checks the given encrypted data.
 *
 * \param[in]  crypto   Pointer to the crypto union
 * \param[in]  add      Starting address of the associated data
 * \param[in]  add_len  Length of the associated data
 * \param[in]  in       Pointer to the input data
 * \param[in]  len      Input and output buffer lengths
 * \param[out] out      Buffer pointer to store the encrypted data
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_auth_and_decrypt(const union sst_crypto_t *crypto,
                                               const uint8_t *add,
                                               uint32_t add_len,
                                               const uint8_t *in,
                                               uint32_t len,
                                               uint8_t *out);

/**
 * \brief Generates authentication MAC value for give data
 *
 * \param[in,out] crypto   Pointer to the crypto union
 * \param[in]     add      Starting address of the data to authenticate
 * \param[in]     add_len  Length of data to authenticate
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_generate_auth_tag(union sst_crypto_t *crypto,
                                                const uint8_t *add,
                                                uint32_t add_len);

/**
 * \brief Authenticate give data against the tag
 *
 * \param[in] crypto   Pointer to the crypto union
 * \param[in] add      Starting address of the data to authenticate
 * \param[in] add_len  Length of data to authenticate
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_crypto_authenticate(const union sst_crypto_t *crypto,
                                           const uint8_t *add,
                                           uint32_t add_len);

/**
 * \brief Provides current IV value to crypto layer
 *
 * \param[in] crypto  Pointer to the crypto union
 */
void sst_crypto_set_iv(const union sst_crypto_t *crypto);

/**
 * \brief Gets a new IV value into the buffer
 *
 * \param[out] crypto  Pointer to the crypto union
 */
void sst_crypto_get_iv(union sst_crypto_t *crypto);

#ifdef __cplusplus
}
#endif

#endif /* __SST_CRYPTO_INTERFACE_H__ */
