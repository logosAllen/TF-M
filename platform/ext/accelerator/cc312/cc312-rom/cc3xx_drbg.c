/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "cc3xx_drbg.h"

cc3xx_err_t cc3xx_drbg_init(
    cc3xx_drbg_id_t id,
    struct cc3xx_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
    if (id >= CC3XX_DRBG_MAX) {
        return CC3XX_ERR_DRBG_INVALID_ID;
    }

    state->id = id;

    switch(id) {
    case CC3XX_DRBG_CTR:
        return cc3xx_drbg_ctr_init(
            &state->ctr, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
    case CC3XX_DRBG_HMAC:
        return cc3xx_hmac_drbg_instantiate(
            &state->hmac, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
    case CC3XX_DRBG_HASH:
        return cc3xx_hash_drbg_instantiate(
            &state->hash, entropy, entropy_len, nonce, nonce_len, personalization, personalization_len);
    default:
        return CC3XX_ERR_DRBG_INVALID_ID;
    }
}

cc3xx_err_t cc3xx_drbg_generate(
    struct cc3xx_drbg_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
    switch(state->id) {
    case CC3XX_DRBG_CTR:
        return cc3xx_drbg_ctr_generate(
            &state->ctr, len_bits, returned_bits, additional_input, additional_input_len);
    case CC3XX_DRBG_HMAC:
        return cc3xx_hmac_drbg_generate(
            &state->hmac, len_bits, returned_bits, additional_input, additional_input_len);
    case CC3XX_DRBG_HASH:    
        return cc3xx_hash_drbg_generate(
            &state->hash, len_bits, returned_bits, additional_input, additional_input_len);
    default:
        return CC3XX_ERR_DRBG_INVALID_ID;
    }
}

cc3xx_err_t cc3xx_drbg_reseed(
    struct cc3xx_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
    switch(state->id) {
    case CC3XX_DRBG_CTR:
        return cc3xx_drbg_ctr_reseed(
            &state->ctr, entropy, entropy_len, additional_input, additional_input_len);
    case CC3XX_DRBG_HMAC:
        return cc3xx_hmac_drbg_reseed(
            &state->hmac, entropy, entropy_len, additional_input, additional_input_len);
    case CC3XX_DRBG_HASH:
        return cc3xx_hash_drbg_reseed(
            &state->hash, entropy, entropy_len, additional_input, additional_input_len);
    default:
        return CC3XX_ERR_DRBG_INVALID_ID;
    }
}
