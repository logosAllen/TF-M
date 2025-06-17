/*
 * Copyright (c) 2019-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSA_CRYPTO_ACCELERATOR_CONF_H
#define __PSA_CRYPTO_ACCELERATOR_CONF_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define PSA_CRYPTO_OPAQUE_VENDOR_KEYS

/**
 * \brief The PSA driver location for builtin keys. Arbitrary within the
 *        ranges documented at
 *        https://armmbed.github.io/mbed-crypto/html/api/keys/lifetimes.html#c.psa_key_location_t
 */
#define PSA_CRYPTO_OPAQUE_VENDOR_KEY_LOCATION ((psa_key_location_t)0x800002)

#define PSA_CRYPTO_OPAQUE_IS_VENDOR_KEY(key_attr) \
            (PSA_KEY_LIFETIME_GET_LOCATION(psa_get_key_lifetime(key_attr)) == \
            PSA_CRYPTO_OPAQUE_VENDOR_KEY_LOCATION)

#define PSA_CRYPTO_OPAQUE_VENDOR_KEY_ID(key_attr) ((size_t)psa_get_key_id(key_attr))

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __PSA_CRYPTO_ACCELERATOR_CONF_H */
