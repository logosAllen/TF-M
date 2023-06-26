/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "cc3xx_hash.h"
#include "cc3xx_hash_drbg.h"
#include "cc3xx_endian_helpers.h"

#define SET_CONDITIONAL(res, a, b, p) \
    res = (((a)*(p)) | ((b)*(!(p))))

/* acc = acc + val, assumes BE */
static uint32_t long_acc(uint8_t *acc, const uint8_t *val,
                         size_t acc_size, size_t val_size)
{
    uint32_t carry = 0;
    for (size_t i = 0; i < acc_size; ++i) { /* Assumes BE encoding */
        uint8_t sum = acc[acc_size - 1 - i] + (i < val_size ? val[val_size - 1 - i] : 0) + carry;
        uint8_t val = (sum < acc[acc_size - 1 - i]); /* 1 if there has been an overflow */
        /* in case sum == left[i], it might be that there was an overflow if
         * right[i] = 0xFF and carry = 1, but no overflow if right[i] =
         * 0x00 and carry = 0, i.e. the indication of overflow is indeed
         * the value of carry
         */
        SET_CONDITIONAL(carry, val, carry, sum != acc[acc_size - 1 - i]);
        acc[acc_size - 1 - i] = sum;
    }
    return carry;
}

/* Hardcode support for SHA-256 based HMAC only */
static const cc3xx_hash_alg_t alg = CC3XX_HASH_ALG_SHA256;

/* masks the last SHA-256 output */
static void mask_last_output(size_t out_len_bits, const uint32_t *in, uint8_t *out)
{
    /* We need to mask the last full output in case len_bits % 256 is different than 0 */
    if (out_len_bits % (SHA256_OUTPUT_SIZE*8)) {
        const size_t full_bytes = (out_len_bits % (SHA256_OUTPUT_SIZE*8)) / 8;
        memcpy(out, in, full_bytes);
    } else {
        memcpy(out, in, SHA256_OUTPUT_SIZE);
    }
}

static cc3xx_err_t hash_df(
    const uint8_t *data[],
    const size_t data_len[],
    uint8_t *out,
    size_t out_len_bits)
{
    const size_t num_hash = (out_len_bits + SHA256_OUTPUT_SIZE*8 - 1)/(SHA256_OUTPUT_SIZE*8);
    cc3xx_err_t err;
    uint8_t *p = (uint8_t *)&out_len_bits; /* p[0]: LSB, ... , p[3]: MSB, i.e. assumes Little Endian */
    uint8_t counter_no_bits[5] = {0x01, p[3], p[2], p[1], p[0]}; /* 0x01 || no_of_bits_to_return  */

    /* For a big endian machine we need to swap the bytes of the 32-bit word out_len_bits */
    if (is_big_endian()) {
        uint32_t *p = (uint32_t *) &counter_no_bits[1];
        *p = bswap_32(*p);
    }

    uint32_t temp[SHA256_OUTPUT_SIZE/4];
    for (int i=0; i<num_hash; i++, out += SHA256_OUTPUT_SIZE) {

        if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        if ((err = cc3xx_hash_update(counter_no_bits, sizeof(counter_no_bits))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        for (int j=0; j < 3 && data_len[j] != 0; j++)
            if ((err = cc3xx_hash_update(data[j], data_len[j])) != CC3XX_ERR_SUCCESS)
                goto wrap_up;

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

        if (i != num_hash-1)
            memcpy(out, temp, SHA256_OUTPUT_SIZE);

        counter_no_bits[0]++;
    }

    out -= SHA256_OUTPUT_SIZE;

    mask_last_output(out_len_bits, temp, out);

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_hash_drbg_instantiate(
    struct cc3xx_hash_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
    cc3xx_err_t err;

    const uint8_t *data[3] = {entropy, nonce, personalization};
    size_t data_len[3] = {entropy_len, nonce_len, personalization_len};

    if ((err = hash_df(data, data_len, state->v, CC3XX_HASH_DRBG_SEEDLEN*8)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    uint8_t byte0 = 0x0;
    data[0] = &byte0; data[1] = state->v; data[2] = NULL;
    data_len[0] = sizeof(byte0); data_len[1] = sizeof(state->v); data_len[2] = 0;

    if ((err = hash_df(data, data_len, state->c, CC3XX_HASH_DRBG_SEEDLEN*8)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter = 1;

wrap_up:
    return err;
}

static cc3xx_err_t hash_gen(uint8_t *v, size_t out_len_bits, uint8_t *returned_bits)
{
    cc3xx_err_t err;

    size_t m = (out_len_bits + 255) / 256;
    uint8_t data[CC3XX_HASH_DRBG_SEEDLEN];
    memcpy(data, v, CC3XX_HASH_DRBG_SEEDLEN);

    uint32_t temp[SHA256_OUTPUT_SIZE/4];
    for (int i=0; i<m; i++) {

        if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        if ((err = cc3xx_hash_update(data, sizeof(data))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

        uint8_t byte1 = 0x1;
        (void)long_acc(data, &byte1, sizeof(data), sizeof(byte1));

        if (i != m-1)
            memcpy(returned_bits, temp, SHA256_OUTPUT_SIZE);

        returned_bits += SHA256_OUTPUT_SIZE;
    }

    returned_bits -= SHA256_OUTPUT_SIZE;

    mask_last_output(out_len_bits, temp, returned_bits);

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_hash_drbg_generate(
    struct cc3xx_hash_drbg_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err;

    if (state->reseed_counter == UINT32_MAX) {
        /* When we reach 2^32 invocations we must reseed */
        return CC3XX_ERR_DRBG_RESEED_REQUIRED;
    }

    /* The implementation constraints the output length to be byte aligned to
     * reduce complexity
     */
    assert(len_bits != 0);
    assert((len_bits % 8) == 0);

    uint32_t temp[SHA256_OUTPUT_SIZE/4];
    if (additional_input_len && additional_input != NULL) {
        const uint8_t byte2 = 0x02;

        if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        if ((err = cc3xx_hash_update(&byte2, sizeof(byte2))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;
        if ((err = cc3xx_hash_update(state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;
        if ((err = cc3xx_hash_update(additional_input, additional_input_len)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);
        (void)long_acc(state->v, (uint8_t *)temp, sizeof(state->v), sizeof(temp));
    }

    if ((err = hash_gen(state->v, len_bits, returned_bits)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    const uint8_t byte3 = 0x03;
    if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_hash_update(&byte3, sizeof(byte3))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;
    if ((err = cc3xx_hash_update(state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

    /* V = V + H + C + reseed_counter */
    (void)long_acc(state->v, (uint8_t *)temp, sizeof(state->v), sizeof(temp));
    (void)long_acc(state->v, state->c, sizeof(state->v), sizeof(state->c));

    uint8_t reseed_counter[4];
    uint32_t *p_reseed_counter = (uint32_t *) reseed_counter;
    /* For a LE machine we need to swap the bytes of the 32-bit word, long_acc assumes BE*/
    if (!is_big_endian()) {
        *p_reseed_counter = bswap_32(state->reseed_counter);
    } else {
        *p_reseed_counter = state->reseed_counter;
    }

    (void)long_acc(state->v, reseed_counter, sizeof(state->v), sizeof(reseed_counter));

    state->reseed_counter++;

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_hash_drbg_reseed(
    struct cc3xx_hash_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err;

    uint8_t temp[1 + sizeof(state->v)] = {0x01}; /* This is for byte1 + V. Note that hash_df does not work in-place */
    memcpy(&temp[1], state->v, sizeof(state->v));
    const uint8_t *data[3] = {temp, entropy, additional_input};
    size_t data_len[3] = {sizeof(temp), entropy_len, additional_input_len};

    if ((err = hash_df(data, data_len, state->v, CC3XX_HASH_DRBG_SEEDLEN*8)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    const uint8_t byte0 = 0x0;
    data[0] = &byte0; data[1] = state->v; data[2] = NULL;
    data_len[0] = sizeof(byte0); data_len[1] = sizeof(state->v); data_len[2] = 0;

    if ((err = hash_df(data, data_len, state->c, CC3XX_HASH_DRBG_SEEDLEN*8)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter = 1;

wrap_up:
    return err;
}
