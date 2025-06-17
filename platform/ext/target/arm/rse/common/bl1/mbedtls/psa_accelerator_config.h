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

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __PSA_CRYPTO_ACCELERATOR_CONF_H */
