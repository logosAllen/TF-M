/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_drbg.h"

cc3xx_err_t cc3xx_drbg_instantiate(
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

cc3xx_err_t cc3xx_drbg_generate(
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

cc3xx_err_t cc3xx_drbg_reseed(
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
