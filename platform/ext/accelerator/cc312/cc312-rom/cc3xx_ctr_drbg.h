/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_CTR_DRBG_H__
#define __CC3XX_CTR_DRBG_H__

#include "cc3xx_error.h"
#include "cc3xx_aes.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief CTR mode uses AES only as underlying block cipher
 * 
 */
#define CC3XX_CTR_DRBG_BLOCKLEN (16)

/**
 * @brief CTR mode uses AES-128 only as underlying block cipher
 * 
 */
#define CC3XX_CTR_DRBG_KEYLEN (16)

/**
 * @brief CTR_DRBG defines SEEDLEN as BLOCKLEN + KEYLEN
 * 
 */
#define CC3XX_CTR_DRBG_SEEDLEN (CC3XX_CTR_DRBG_BLOCKLEN + CC3XX_CTR_DRBG_KEYLEN)

/**
 * @brief Contains the state of the CTR_DRBG
 *
 */
struct cc3xx_ctr_drbg_state_t {
    uint8_t v[CC3XX_CTR_DRBG_BLOCKLEN];
    uint8_t k[CC3XX_CTR_DRBG_KEYLEN];
    uint32_t reseed_counter;
};

/**
 * @brief Instantiate the CTR_DRBG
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
cc3xx_err_t cc3xx_ctr_drbg_instantiate(
    struct cc3xx_ctr_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len);

/**
 * @brief Generates random bits from the CTR_DRBG instance
 *
 * @param state Pointer to an instantiated CTR_DRBG generator
 * @param len_bits Size in bits to be generated. Must be byte aligned for simplicity
 * @param returned_bits Pointer holding the returned random bit string
 * @param additional_input Pointer to the additional input to be used
 * @param additional_input_len Size in bytes of the additional input to be used
 * @return cc3xx_err_t 
 */
cc3xx_err_t cc3xx_ctr_drbg_generate(
    struct cc3xx_ctr_drbg_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len);

/**
 * @brief Reseeds the CTR_DRBG
 *
 * @param state A pointer to a state structure
 * @param entropy Entropy to be used for reseeding
 * @param entropy_len Size in bytes of the entropy pointed by \param entropy
 * @param additional_input Optional pointer containing additional input for reseeding
 * @param additional_input_len Size in bytes of the buffer pointed by \param additional_input
 * @return cc3xx_err_t 
 */
cc3xx_err_t cc3xx_ctr_drbg_reseed(
    struct cc3xx_ctr_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len);

#ifdef __cplusplus
}
#endif

#endif /* __CC3XX_CTR_DRBG_H__ */
