/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_PSA_RANDOM_H
#define CC3XX_PSA_RANDOM_H

/** \file cc3xx_psa_random.h
 *
 * This file contains the declaration of the entry points associated to the
 * random generation capability as described by the PSA Cryptoprocessor
 * Driver interface specification
 *
 */

#include "psa/crypto.h"
#include "cc3xx_crypto_primitives.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 
 *
 * @param context 
 * @return psa_status_t 
 */
psa_status_t cc3xx_init_random(cc3xx_random_context_t *context);

/**
 * @brief 
 *
 * @param context 
 * @param entropy 
 * @param entropy_size 
 * @return psa_status_t 
 */
psa_status_t cc3xx_add_entropy(
    cc3xx_random_context_t *context,
    const uint8_t *entropy,
    size_t entropy_size);

/**
 * @brief 
 *
 * @param context 
 * @param output 
 * @param output_size 
 * @param output_length 
 * @return psa_status_t 
 */
psa_status_t cc3xx_get_random(
    cc3xx_random_context_t *context,
    uint8_t *output,
    size_t output_size,
    size_t *output_length);

#ifdef __cplusplus
}
#endif
#endif /* CC3XX_PSA_RANDOM_H */
