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

#ifdef __cplusplus
}
#endif

#endif /* __CC3XX_CRYPTO_PRIMITIVES_PRIVATE_H__ */
