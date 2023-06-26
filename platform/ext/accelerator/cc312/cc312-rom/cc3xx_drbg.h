/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_DRBG_H__
#define __CC3XX_DRBG_H__

/**
 * @file Contains a generic interface towards a DRBG mechanism that
 *       must be selected at build time
 */

#include <stdint.h>
#include <stddef.h>
#include "cc3xx_error.h"
#include "cc3xx_config.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(CC3XX_CONFIG_DRBG_IS_HMAC) +   \
    defined(CC3XX_CONFIG_DRBG_IS_HASH) +   \
    defined(CC3XX_CONFIG_DRBG_IS_CTR) != 1
#error "Only one DRBG type can be configured on the generic interface"
#endif

#if defined(CC3XX_CONFIG_DRBG_IS_HMAC)
#include "cc3xx_hmac_drbg.h"
#endif

#if defined(CC3XX_CONFIG_DRBG_IS_HASH)
#include "cc3xx_hash_drbg.h"
#endif

#if defined(CC3XX_CONFIG_DRBG_IS_CTR)
#include "cc3xx_ctr_drbg.h"
#endif

/**
 * @brief Generic context for a DRBG generator
 *
 */
typedef
#if defined(CC3XX_CONFIG_DRBG_IS_HMAC)
    struct cc3xx_hmac_drbg_state_t
#endif
#if defined(CC3XX_CONFIG_DRBG_IS_HASH)
    struct cc3xx_hash_drbg_state_t
#endif
#if defined(CC3XX_CONFIG_DRBG_IS_CTR)
    struct cc3xx_ctr_drbg_state_t
#endif
    cc3xx_drbg_state_s;

/**
 * @brief Instantiate the DRBG
 *
 * @param state A pointer to a state structure
 * @param entropy Buffer containing the entropy for the instantiation
 * @param entropy_len Size in bytes of the entropy buffer \param entropy
 * @param nonce Buffer containing the nonce
 * @param nonce_len Size in bytes of the nonce buffer \param nonce
 * @param personalization Buffer containing the personalization string
 * @param personalization_len Size in bytes of the personalization buffer \param personalization
 * @return cc3xx_err_t 
 */
static inline cc3xx_err_t cc3xx_drbg_instantiate(
    cc3xx_drbg_state_s *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
#if defined(CC3XX_CONFIG_DRBG_IS_HMAC)
    return cc3xx_hmac_drbg_instantiate(
        state, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_HASH)
    return cc3xx_hash_drbg_instantiate(
        state, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_CTR)
    return cc3xx_ctr_drbg_instantiate(
        state, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
#endif
}

/**
 * @brief Generates random bits from the DRBG instance
 *
 * @param state Pointer to an instantiated DRBG generator
 * @param len_bits Size in bits to be generated. Must be byte aligned for simplicity
 * @param returned_bits Pointer holding the returned random bit string
 * @param additional_input Pointer to the additional input to be used
 * @param additional_input_len Size in bytes of the additional input to be used
 * @return cc3xx_err_t 
 */
static inline cc3xx_err_t cc3xx_drbg_generate(
    cc3xx_drbg_state_s *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
#if defined(CC3XX_CONFIG_DRBG_IS_HMAC)
    return cc3xx_hmac_drbg_generate(
        state, len_bits, returned_bits, additional_input, additional_input_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_HASH)
    return cc3xx_hash_drbg_generate(
        state, len_bits, returned_bits, additional_input, additional_input_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_CTR)
    return cc3xx_ctr_drbg_generate(
        state, len_bits, returned_bits, additional_input, additional_input_len);
#endif
}

/**
 * @brief Reseeds the DRBG
 *
 * @param state A pointer to a state structure
 * @param entropy Entropy to be used for reseeding
 * @param entropy_len Size in bytes of the entropy pointed by \param entropy
 * @param additional_input Optional pointer containing additional input for reseeding
 * @param additional_input_len Size in bytes of the buffer pointed by \param additional_input
 * @return cc3xx_err_t 
 */
static inline cc3xx_err_t cc3xx_drbg_reseed(
    cc3xx_drbg_state_s *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
#if defined(CC3XX_CONFIG_DRBG_IS_HMAC)
    return cc3xx_hmac_drbg_reseed(
        state, entropy, entropy_len, additional_input, additional_input_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_HASH)
    return cc3xx_hash_drbg_reseed(
        state, entropy, entropy_len, additional_input, additional_input_len);
#elif defined(CC3XX_CONFIG_DRBG_IS_CTR)
    return cc3xx_ctr_drbg_reseed(
        state, entropy, entropy_len, additional_input, additional_input_len);
#endif
}

#ifdef __cplusplus
}
#endif

#endif /* __CC3XX_DRBG_H__ */
