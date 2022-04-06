/*
 * Copyright (c) 2018-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CRYPTO_API_H__
#define __TFM_CRYPTO_API_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "tfm_crypto_defs.h"
#include "psa/crypto_client_struct.h"

/**
 * \def Macro defining the prototype of a module function entry point built
 *      from the name of the module itself. Used for modules that require
 *      the encoded key as input parameter
 */
#define INTERFACE_MODULE_API_WITH_KEY(module_name) \
    psa_status_t tfm_crypto_##module_name##_interface(psa_invec[],            \
                                                      size_t,                 \
                                                      psa_outvec[],           \
                                                      size_t,                 \
                                                      mbedtls_svc_key_id_t *)
/**
 * \def Macro defining the prototype of a module function entry point built
 *      from the name of the module itself. Used for modules that don't require
 *      the encoded key as input parameter
 */
#define INTERFACE_MODULE_API_NO_KEY(module_name) \
    psa_status_t tfm_crypto_##module_name##_interface(psa_invec[],            \
                                                      size_t,                 \
                                                      psa_outvec[],           \
                                                      size_t)
/**
 * \brief List of possible operation types supported by the TFM based
 *        implementation. This type is needed by the operation allocation,
 *        lookup and release functions.
 *
 */
enum tfm_crypto_operation_type {
    TFM_CRYPTO_OPERATION_NONE = 0,
    TFM_CRYPTO_CIPHER_OPERATION = 1,
    TFM_CRYPTO_MAC_OPERATION = 2,
    TFM_CRYPTO_HASH_OPERATION = 3,
    TFM_CRYPTO_KEY_DERIVATION_OPERATION = 4,
    TFM_CRYPTO_AEAD_OPERATION = 5,

    /* Used to force the enum size */
    TFM_CRYPTO_OPERATION_TYPE_MAX = INT_MAX
};

/**
 * \brief Initialise the service
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_init(void);

/**
 * \brief Initialise the Alloc module
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_init_alloc(void);

/**
 * \brief Returns the ID of the caller
 *
 * \param[out] id Pointer to hold the ID of the caller
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_get_caller_id(int32_t *id);

/**
 * \brief Gets key attributes from client key attributes.
 *
 * \param[in]  client_key_attr  Client key attributes
 * \param[in]  client_id        Partition ID of the calling client
 * \param[out] key_attributes   Key attributes
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_key_attributes_from_client(
                    const struct psa_client_key_attributes_s *client_key_attr,
                    int32_t client_id,
                    psa_key_attributes_t *key_attributes);

/**
 * \brief Converts key attributes to client key attributes.
 *
 * \param[in]  key_attributes   Key attributes
 * \param[out] client_key_attr  Client key attributes
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_key_attributes_to_client(
                        const psa_key_attributes_t *key_attributes,
                        struct psa_client_key_attributes_s *client_key_attr);

/**
 * \brief Allocate an operation context in the backend
 *
 * \param[in]  type   Type of the operation context to allocate
 * \param[out] handle Pointer to hold the allocated handle
 * \param[out  ctx    Double pointer to the corresponding context
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_operation_alloc(enum tfm_crypto_operation_type type,
                                        uint32_t *handle,
                                        void **ctx);
/**
 * \brief Release an operation context in the backend
 *
 * \param[in] handle Pointer to the handle of the context to release
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_operation_release(uint32_t *handle);
/**
 * \brief Look up an operation context in the backend for the corresponding
 *        frontend operation
 *
 * \param[in]  type   Type of the operation context to look up
 * \param[in]  handle Handle of the context to lookup
 * \param[out] ctx    Double pointer to the corresponding context
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_operation_lookup(enum tfm_crypto_operation_type type,
                                         uint32_t handle,
                                         void **ctx);
/**
 * \brief This function acts as interface from the framework dispatching
 *        calls to the underlying PSA Crypto library which implements the
 *        PSA Crypto APIs. It is based on the Uniform Signatures prototype.
 *
 * \param[in]  in_vec   Array of invec parameters
 * \param[in]  in_len   Length of the valid entries in in_vec
 * \param[out] out_vec  Array of outvec parameters
 * \param[in]  out_len  Length of the valid entries in out_vec
 *
 * \return Return values as described in \ref psa_status_t
 */
psa_status_t tfm_crypto_psa_library_dispatcher(psa_invec in_vec[],
                                               size_t in_len,
                                               psa_outvec out_vec[],
                                               size_t out_len);
/**
 * \def X-macro listing the different modules that make the TF-M Crypto
 *      service. Each module has a single entry point function that
 *      dispatches to the corresponding PSA Crypto API in the underlying
 *      library. These modules require the encoded key as input parameter
 */
#define LIST_TFM_CRYPTO_INTERFACE_MODULES_WITH_KEY \
    X(key_management)                              \
    X(mac)                                         \
    X(cipher)                                      \
    X(aead)                                        \
    X(asymmetric)                                  \
    X(key_derivation)

#define X(module_name) INTERFACE_MODULE_API_WITH_KEY(module_name);
LIST_TFM_CRYPTO_INTERFACE_MODULES_WITH_KEY
#undef X

/**
 * \def X-macro listing the different modules that make the TF-M Crypto
 *      service. Each module has a single entry point function that
 *      dispatches to the corresponding PSA Crypto API in the underlying
 *      library. These modules don't require the encoded key as input parameter
 */
#define LIST_TFM_CRYPTO_INTERFACE_MODULES_NO_KEY \
    X(random)                                    \
    X(hash)

#define X(module_name) INTERFACE_MODULE_API_NO_KEY(module_name);
LIST_TFM_CRYPTO_INTERFACE_MODULES_NO_KEY
#undef X

#ifdef __cplusplus
}
#endif

#endif /* __TFM_CRYPTO_API_H__ */
