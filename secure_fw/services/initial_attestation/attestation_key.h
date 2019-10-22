/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATTESTATION_KEY_H__
#define __ATTESTATION_KEY_H__

#include "psa/initial_attestation.h"
#include "psa/crypto.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Get the initial attestation private key from platform layer and
 *        register it to Crypto service to sign the token.
 *
 * \param[out] key_handle_private  Pointer to the key handle allocated for the
 *                                 private key
 *
 * Private key MUST be present on the device, otherwise token cannot be signed.
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS   Key(s) was registered.
 * \retval  PSA_ATTEST_ERR_GENERAL   Key(s) could not be registered.
 */
enum psa_attest_err_t
attest_register_initial_attestation_key();

/**
 * \brief Unregister the initial attestation private key from Crypto service
 *        to do not occupy key slot.
 *
 * \param[in] key_handle_private  Key handle associated to the private key
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS   Key(s) was unregistered.
 * \retval  PSA_ATTEST_ERR_GENERAL   Key(s) could not be unregistered.
 */
enum psa_attest_err_t
attest_unregister_initial_attestation_key();

/**
 * \brief Get the initial attestation private key.
 *
 * \param[out] key_handle Key handle for private key
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS   Private key was successfully returned.
 * \retval  PSA_ATTEST_ERR_GENERAL   Private key could not be returned.
 */

enum psa_attest_err_t
attest_get_initial_attestation_private_key(psa_key_handle_t *key_handle);

/**
 * \brief Get the public key derived from the initial attestation private key.
 *
 * \param[out] public_key Pointer to public key buffer.
 * \param[out] public_key Size of public key.
 *
 * \retval  PSA_ATTEST_ERR_SUCCESS   Public key was successfully returned.
 * \retval  PSA_ATTEST_ERR_GENERAL   Public key could not be returned.
 */

enum psa_attest_err_t
attest_get_initial_attestation_public_key(uint8_t **public_key,
                                          size_t *public_key_len,
                                          psa_ecc_curve_t *public_key_curve);
#ifdef __cplusplus
}
#endif

#endif /* __ATTESTATION_KEY_H__ */
