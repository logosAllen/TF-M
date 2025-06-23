/*
 * Copyright (c) 2025, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSA_CRYPTO_OPAQUE_KEYS_H
#define __PSA_CRYPTO_OPAQUE_KEYS_H

#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include "crypto_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define PSA_CRYPTO_OPAQUE_KEYS

/**
 * \brief The PSA driver location for builtin keys. Arbitrary within the
 *        ranges documented at
 *        https://armmbed.github.io/mbed-crypto/html/api/keys/lifetimes.html#c.psa_key_location_t
 */
#define PSA_OPAQUE_KEY_LOCATION ((psa_key_location_t)0x800002)

/* Persistent key with a vendor-specified lifetime. */
#define PSA_OPAQUE_KEY_PERSISTENT ((psa_key_persistence_t)128)

#define PSA_OPAQUE_KEY_LIFETIME PSA_KEY_LIFETIME_FROM_PERSISTENCE_AND_LOCATION(\
                                     PSA_KEY_LIFETIME_PERSISTENT, PSA_OPAQUE_KEY_LOCATION)

#define PSA_OPAQUE_KEY_ID_INVALID (UINT_MAX)

/* Return true if the key is opaque, false otherwise */
#define PSA_IS_OPAQUE_KEY(key_attr) (psa_get_key_lifetime(key_attr) == PSA_OPAQUE_KEY_LIFETIME)

/* Return true of the opaque key is invalid */
#define PSA_IS_OPAQUE_KEY_INVALID(key_id) ((enum opaque_key_id_t)key_id == PSA_OPAQUE_KEY_ID_INVALID)

/**
 * @brief           Return the corresponding key size of the corresponding
 *                  opaque key.
 *
 * @param key_id    Opaque key ID.
 * @return size_t   The opaque key ID size in bytes.
 */
size_t psa_opaque_key_size(size_t key_id);

/**
 * @brief           translate the key id of an opaque key to its corresponding
 *                  HW key ID. The latter makes sense to actual consumer of
 *                  the key.
 *
 * @param[in] key_id    The opaque key ID.
 * @return size_t       The HW key slot ID.
 */
size_t psa_opaque_key_id_to_hw_id(size_t key_id);

/**
 * @brief           translate the key id of a HW key to its corresponding
 *                  Opaque key ID.
 *
 * @param[in] key_id    The HW key slot ID.
 * @return size_t       The opaque key ID.
 */
size_t psa_hw_key_id_to_opaque_id(size_t key_id);

/**
 * @brief           Initialise the key attributes of an opaque key.
 *
 * @param[in,out] attributes       Key attributes to initialize.
 * @param[in]     key_id           Opaque key ID.
 * @param[in]     alg              PSA Alg, used to set the key type.
 * @param[out]    key_buffer       key buffer which stores the opaque key ID.
 * @param[out]    key_buffer_size  Key buffer size.
 * @return psa_status_t
 */
psa_status_t psa_opaque_key_attributes_init(psa_key_attributes_t *attributes,
                                            psa_key_id_t key_id,
                                            psa_algorithm_t alg,
                                            const uint8_t **key_buffer,
                                            size_t *key_buffer_size);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __PSA_CRYPTO_OPAQUE_KEYS_H */
