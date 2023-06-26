/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "cc3xx_hmac.h"
#include "cc3xx_hmac_drbg.h"

#define BITS_TO_BYTES(x) (((x) + 7)/8)
#define BYTES_TO_BITS(x) ((x)*8)

/**
 * @brief Update the state (K,V)
 *
 * @param state A pointer to a state structure
 * @param data Inputs for the update operation, passed as an array of 3 const uint8_t *
 * @param data_len Lengths for the update operation, passed as an array of 3 size_t
 * @return cc3xx_err_t
 */
static cc3xx_err_t cc3xx_hmac_drbg_update(
    struct cc3xx_hmac_drbg_state_t *state,
    const uint8_t *data[], const size_t data_len[])
{
    const uint8_t byte0 = 0x00; const uint8_t byte1 = 0x01;
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    /* 1. K = HMAC(K, V || 0x00 || provided_data) */
    if ((err = cc3xx_hmac_set_key(&state->h, (const uint8_t *)state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, (const uint8_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, &byte0, sizeof(byte0))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    /* provided_data can be given into up to 3 chunks, starting from 0 index */
    for (int i=0; i < 3 && data_len[i] != 0; i++)
        if ((err = cc3xx_hmac_update(&state->h, data[i], data_len[i])) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

    if ((err = cc3xx_hmac_finish(&state->h, state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    /* 2. V = HMAC(K, V) */
    if ((err = cc3xx_hmac_set_key(&state->h, (const uint8_t *)state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, (const uint8_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_finish(&state->h, state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    /* 3. If no provided_data has been passed, just return here */
    if (data_len[0] == 0 && data_len[1] == 0 && data_len[2] == 0)
        goto wrap_up;

    /* 4. K = HMAC(K, V || 0x01 || provided_data) */
    if ((err = cc3xx_hmac_set_key(&state->h, (const uint8_t *)state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, (const uint8_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, &byte1, sizeof(byte1))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    for (int i=0; i < 3 && data_len[i] != 0; i++)
        if ((err = cc3xx_hmac_update(&state->h, data[i], data_len[i])) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

    if ((err = cc3xx_hmac_finish(&state->h, state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    /* 5. V = HMAC(K, V) */
    if ((err = cc3xx_hmac_set_key(&state->h, (const uint8_t *)state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_update(&state->h, (const uint8_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hmac_finish(&state->h, state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    /* return updated (K, V) state */
wrap_up:
    return err;
}

cc3xx_err_t cc3xx_hmac_drbg_instantiate(
    struct cc3xx_hmac_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    /* Initialize the state */
    memset(state->v, 0x01, sizeof(state->v));
    memset(state->k, 0x00, sizeof(state->k));

    /* Prepare the seed material to be passed to update() */
    const uint8_t *seed[3] = {entropy, nonce, personalization};
    const size_t seed_len[3] = {entropy_len, nonce_len, personalization_len};

    err = cc3xx_hmac_drbg_update(state, seed, seed_len);

    state->reseed_counter = 1;

    return err;
}

cc3xx_err_t cc3xx_hmac_drbg_generate(
    struct cc3xx_hmac_drbg_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    if (state->reseed_counter == UINT32_MAX) {
        /* When we reach 2^32 invocations we must reseed */
        err = CC3XX_ERR_DRBG_RESEED_REQUIRED;
        goto wrap_up;
    }

    if (additional_input_len && additional_input != NULL) {
        const uint8_t *data[] = {additional_input, NULL, NULL};
        size_t data_len[] = {additional_input_len, 0, 0};
        if ((err = cc3xx_hmac_drbg_update(state, data, data_len)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;
    }

    /* While len(temp) < requested_number_of_bits, as per spec */
    size_t generated_bits = 0;
    while (generated_bits < len_bits) {
        uint32_t temp[CC3XX_HMAC_DRBG_OUTLEN/4];
        /* V = HMAC(K, V) */
        if ((err = cc3xx_hmac_set_key(&state->h, (const uint8_t *)state->k, sizeof(state->k))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        if ((err = cc3xx_hmac_update(&state->h, (const uint8_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        if ((err = cc3xx_hmac_finish(&state->h, temp, CC3XX_HMAC_DRBG_OUTLEN)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        size_t bytes_to_copy = len_bits - generated_bits < BYTES_TO_BITS(CC3XX_HMAC_DRBG_OUTLEN) ?
                               BITS_TO_BYTES(len_bits - generated_bits) : CC3XX_HMAC_DRBG_OUTLEN;
        memcpy(&returned_bits[BITS_TO_BYTES(generated_bits)], temp, bytes_to_copy);
        generated_bits += BYTES_TO_BITS(CC3XX_HMAC_DRBG_OUTLEN);

        memcpy(state->v, temp, CC3XX_HMAC_DRBG_OUTLEN);
    }

    /* We need to mask the last byte in case len_bits % 8 is different than 0 */
    if (len_bits % 8) {
        uint8_t mask = 0UL;
        for (int i=0; i<len_bits % 8; i++)
            mask |= 1UL << (8-i-1);

        returned_bits[BITS_TO_BYTES(len_bits)-1] &= mask;
    }

    /* The update is done with no additional_input to update() */
    const uint8_t *data[3] = {additional_input, NULL, NULL};
    const size_t data_len[3] = {additional_input_len, 0, 0};

    err = cc3xx_hmac_drbg_update(state, data, data_len);

    state->reseed_counter++;

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_hmac_drbg_reseed(
    struct cc3xx_hmac_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    /* The update is done with no personalization string update() */
    const uint8_t *data[3] = {entropy, additional_input, NULL};
    const size_t data_len[3] = {entropy_len, additional_input_len, 0};

    if ((err = cc3xx_hmac_drbg_update(state, data, data_len)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter = 1;

wrap_up:
    return err;
}
