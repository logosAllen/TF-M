/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** \file cc3xx_psa_random.c
 *
 * This file contains the implementations of the entry points associated to the
 * random generation capability as described by the PSA Cryptoprocessor Driver
 * interface specification.
 */

#include "cc3xx_config.h"
#include "cc3xx_drbg.h"
#include "cc3xx_rng.h"

#if defined(CC3XX_CONFIG_ENABLE_RANDOM_HASH_DRBG) + \
    defined(CC3XX_CONFIG_ENABLE_RANDOM_HMAC_DRBG) + \
    defined(CC3XX_CONFIG_ENABLE_RANDOM_CTR_DRBG)
#error "CC3XX configuration must have a single DRBG construction enabled"
#endif

psa_status_t cc3xx_init_random(cc3xx_random_context_t *context)
{
    cc3xx_err_t err;
    cc3xx_drbg_id_t conf_drbg_type =
#ifdef CC3XX_CONFIG_ENABLE_RANDOM_CTR_DRBG
    CC3XX_DRBG_CTR;
#elif CC3XX_CONFIG_ENABLE_RANDOM_HMAC_DRBG
    CC3XX_DRBG_HMAC;
#elif CC3XX_CONFIG_ENABLE_RANDOM_HASH_DRBG
    CC3XX_DRBG_HASH;
#endif
    uint8_t initial_entropy[32]; /* 256 bit of initial entropy */

    err = cc3xx_rng_get_random(initial_entropy, sizeof(initial_entropy));
    if (err != CC3XX_ERR_SUCCESS) {
        return PSA_ERROR_INSUFFICIENT_ENTROPY;
    }

    err = cc3xx_drbg_init(conf_drbg_type, &(context->state),
                          initial_entropy, sizeof(initial_entropy),
                          NULL, 0, NULL, 0);
    if (err != CC3XX_ERR_SUCCESS) {
        return PSA_ERROR_GENERIC_ERROR; /* ToDo: Map from CC3XX to PSA */
    }

    return PSA_SUCCESS;
}

psa_status_t cc3xx_add_entropy(
    cc3xx_random_context_t *context,
    const uint8_t *entropy,
    size_t entropy_size)
{
    return PSA_ERROR_NOT_SUPPORTED;
}

psa_status_t cc3xx_get_random(cc3xx_random_context_t *context,
                             uint8_t *output,
                             size_t output_size,
                             size_t *output_length)
{
    return PSA_ERROR_NOT_SUPPORTED;
}