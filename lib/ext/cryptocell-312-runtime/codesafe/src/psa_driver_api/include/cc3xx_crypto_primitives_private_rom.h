/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** \file cc3xx_crypto_primitives_private_rom.h
 *
 * This file contains the definition of public types associated
 * to the CC3XX driver, based on the refactored cc3xx-rom driver
 * only. Once the migration of the PSA driver API is completed,
 * this will be become the only private type definition header
 *
 */

#ifndef CC3XX_CRYPTO_PRIMITIVES_PRIVATE_ROM_H
#define CC3XX_CRYPTO_PRIMITIVES_PRIVATE_ROM_H

/* Include the public header first as it contains the typedefs */
#include "cc3xx_crypto_primitives.h"
#include "cc3xx_psa_api_config.h"
#include "psa/crypto.h"

/* Include for the refactored low level driver components */
#include "cc3xx_drbg.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \struct cc3xx_random_context_s
 *
 * \brief A structure holding the state information associated to a DRBG
 */
struct cc3xx_random_context_s {
    struct cc3xx_drbg_state_t state; /* State of the generic DRBG interface for CC3XX */
};

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_CRYPTO_PRIMITIVES_PRIVATE_ROM_H */
