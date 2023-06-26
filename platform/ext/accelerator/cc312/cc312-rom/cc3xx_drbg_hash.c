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
#include "cc3xx_drbg_hash.h"
#include "cc3xx_endian_helpers.h"
#include "cc3xx_pka.h"
#ifdef CC3XX_CONFIG_DPA_MITIGATIONS_ENABLE
#include "cc3xx_stdlib.h"
#endif

/** \note Throughout the file sizeof(state_v) and sizeof(constant_c) are
 *        decreased by 1 byte because they have been defined with 1 byte
 *        more in the \ref struct cc3xx_drbg_hash_state_t to be 4 bytes
 *        aligned
 */

static void long_acc(uint8_t *acc, const uint8_t *val, size_t acc_size, size_t val_size)
{
    /* Need to convert BE -> LE -> BE again if PKA is configured for LE */
    cc3xx_pka_reg_id r0, r1;
    assert(acc_size == CC3XX_DRBG_HASH_SEEDLEN);
    /* Accumulation happen only on 440 bit accumulators */
    cc3xx_pka_init(CC3XX_DRBG_HASH_SEEDLEN);
    /* Allocate a register among those not in use, given configured size */
    r0 = cc3xx_pka_allocate_reg();
    /* Initialize the accumulator register with the current value of acc */
    cc3xx_pka_write_reg(r0, (const uint32_t *)acc, CC3XX_DRBG_HASH_SEEDLEN);
    /* Request another register for the value to accumulate */
    r1 = cc3xx_pka_allocate_reg();
    /* Write the value to accumulate into the register */
    cc3xx_pka_write_reg(r1, (const uint32_t *)val, val_size);
    /* Perform the actual operation */
    cc3xx_pka_add(CC3XX_PKA_OP_SIZE_REGISTER, r0, r1, r0);
    /* Read back the accumulator register */
    cc3xx_pka_read_reg(r0, (uint32_t *)acc, CC3XX_DRBG_HASH_SEEDLEN);
    /* Uninit the engine */
    cc3xx_pka_uninit();
}

/* TODO: Remove once happy with verification / debugging */
#ifdef DEBUG_PKA_ACC
#define SET_CONDITIONAL(res, a, b, p) \
    res = (((a)*(p)) | ((b)*(!(p))))

/* acc = acc + val, assumes BE */
static uint32_t long_acc_ref(uint8_t *acc, const uint8_t *val,
                         size_t acc_size, size_t val_size)
{
    assert(acc_size == CC3XX_DRBG_HASH_SEEDLEN);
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
#endif /* DEBUG_PKA_ACC */

/* Hardcode support for SHA-256 based HMAC only */
static const cc3xx_hash_alg_t alg = CC3XX_HASH_ALG_SHA256;

/* masks the last SHA-256 output */
static void mask_last_output(size_t out_len_bits, const uint32_t *in, uint8_t *out)
{
    /* We need to mask the last full output in case len_bits % 256 is different than 0 */
    if (out_len_bits % (SHA256_OUTPUT_SIZE * 8)) {
        const size_t full_bytes = (out_len_bits % (SHA256_OUTPUT_SIZE * 8)) / 8;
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
    const size_t num_hash = (out_len_bits + SHA256_OUTPUT_SIZE * 8 - 1)/(SHA256_OUTPUT_SIZE * 8);
    cc3xx_err_t err;
    uint8_t counter_no_bits[5] = {0x01, 0x00, 0x00, 0x01, 0xB8}; /* 0x01 || no_of_bits_to_return  */
    size_t idx_i, idx_j;
    uint32_t temp[SHA256_OUTPUT_SIZE/4];

    /* Number of bits to return must be fixed to 440 for the implementation, i.e. 0x1B8 */
    assert(out_len_bits == CC3XX_DRBG_HASH_SEEDLEN * 8);

    for (idx_i = 0; idx_i < num_hash; idx_i++, out += SHA256_OUTPUT_SIZE) {

        err = cc3xx_hash_init(alg);
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }

        err = cc3xx_hash_update(counter_no_bits, sizeof(counter_no_bits));
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }

        for (idx_j = 0; idx_j < 3 && data_len[idx_j] != 0; idx_j++) {
            err = cc3xx_hash_update(data[idx_j], data_len[idx_j]);
            if (err != CC3XX_ERR_SUCCESS) {
                return err;
            }
        }

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

        if (idx_i != num_hash - 1) {
            memcpy(out, temp, SHA256_OUTPUT_SIZE);
        }

        counter_no_bits[0]++;
    }

    out -= SHA256_OUTPUT_SIZE;

    mask_last_output(out_len_bits, temp, out);

    return err;
}

cc3xx_err_t cc3xx_drbg_hash_init(
    struct cc3xx_drbg_hash_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
    cc3xx_err_t err;
    uint8_t byte0 = 0x0;
    const uint8_t *data[3] = {entropy, nonce, personalization};
    size_t data_len[3] = {entropy_len, nonce_len, personalization_len};

    err = hash_df(data, data_len, state->value_v, CC3XX_DRBG_HASH_SEEDLEN * 8);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    data[0] = &byte0; data[1] = state->value_v; data[2] = NULL;
    data_len[0] = sizeof(byte0); data_len[1] = sizeof(state->value_v) - 1; data_len[2] = 0;

    err = hash_df(data, data_len, state->constant_c, CC3XX_DRBG_HASH_SEEDLEN * 8);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    state->reseed_counter = 1;

    return err;
}

static cc3xx_err_t hash_gen(uint8_t *v, size_t out_len_bits, uint8_t *returned_bits)
{
    cc3xx_err_t err;
    size_t idx, count;
    size_t m = (out_len_bits + 255) / 256;
    uint8_t data[CC3XX_DRBG_HASH_SEEDLEN] __attribute__((aligned(4)));
    uint32_t temp[SHA256_OUTPUT_SIZE/4];
#ifdef CC3XX_CONFIG_DPA_MITIGATIONS_ENABLE
    size_t num_words_to_copy = CC3XX_DRBG_HASH_SEEDLEN/4;
    for (count = num_words_to_copy, idx = 0; count > 0; ) {
        cc3xx_dpa_hardened_word_copy(
            (uint32_t *)&data[idx], (uint32_t *)&v[idx],
            count > CC3XX_STDLIB_SECURE_COPY_MAX_WORDS ?
                CC3XX_STDLIB_SECURE_COPY_MAX_WORDS : count);
        idx += (count > CC3XX_STDLIB_SECURE_COPY_MAX_WORDS ?
            CC3XX_STDLIB_SECURE_COPY_MAX_WORDS : count) * 4;
        count = count > CC3XX_STDLIB_SECURE_COPY_MAX_WORDS ?
            count - CC3XX_STDLIB_SECURE_COPY_MAX_WORDS: 0;
    }

    for (; idx < CC3XX_DRBG_HASH_SEEDLEN; idx++) {
        data[idx] = v[idx];
    }
#else
    memcpy(data, v, CC3XX_DRBG_HASH_SEEDLEN);
#endif



    for (idx = 0; idx < m; idx++) {
        const uint8_t byte1 = 0x1;

        err = cc3xx_hash_init(alg);
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }

        err = cc3xx_hash_update(data, sizeof(data));
        if (err!= CC3XX_ERR_SUCCESS) {
            return err;
        }

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

        long_acc(data, &byte1, sizeof(data), sizeof(byte1));

        if (idx != m - 1) {
            memcpy(returned_bits, temp, SHA256_OUTPUT_SIZE);
        }

        returned_bits += SHA256_OUTPUT_SIZE;
    }

    returned_bits -= SHA256_OUTPUT_SIZE;

    mask_last_output(out_len_bits, temp, returned_bits);

    return err;
}

cc3xx_err_t cc3xx_drbg_hash_generate(
    struct cc3xx_drbg_hash_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err;
    const uint8_t byte3 = 0x03;
    uint8_t reseed_counter[4]; /* TODO: to be removed when using PKA */
    uint32_t *p_reseed_counter = (uint32_t *) reseed_counter; /* TODO: to be removed when PKA */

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

        err = cc3xx_hash_init(alg);
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }
        err = cc3xx_hash_update(&byte2, sizeof(byte2));
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }
        err = cc3xx_hash_update(state->value_v, sizeof(state->value_v) - 1);
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }
        err = cc3xx_hash_update(additional_input, additional_input_len);
        if (err != CC3XX_ERR_SUCCESS) {
            return err;
        }

        cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);
        long_acc(state->value_v, (uint8_t *)temp, sizeof(state->value_v) - 1, sizeof(temp));
    }

    err = hash_gen(state->value_v, len_bits, returned_bits);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    err = cc3xx_hash_init(alg);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }
    err = cc3xx_hash_update(&byte3, sizeof(byte3));
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }
    err = cc3xx_hash_update(state->value_v, sizeof(state->value_v) - 1);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    cc3xx_hash_finish(temp, SHA256_OUTPUT_SIZE);

    /* V = V + H + C + reseed_counter */
    long_acc(state->value_v, (uint8_t *)temp, sizeof(state->value_v) - 1, sizeof(temp));
    long_acc(
        state->value_v, state->constant_c, sizeof(state->value_v) - 1, sizeof(state->constant_c) - 1);

    /* TODO: SW long_acc assumes everything is BE, remove when using PKA that assumes LE */
    *p_reseed_counter = bswap_32(state->reseed_counter);

    long_acc(state->value_v, reseed_counter, sizeof(state->value_v) - 1, sizeof(reseed_counter));

    state->reseed_counter++;

    return err;
}

cc3xx_err_t cc3xx_drbg_hash_reseed(
    struct cc3xx_drbg_hash_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err;
    const uint8_t byte0 = 0x0;
    /* temporary buffer for (byte1 || V). Note that hash_df does not work in-place */
    uint8_t temp[1 + sizeof(state->value_v) - 1] = {0x01};
    const uint8_t *data[3] = {temp, entropy, additional_input};
    size_t data_len[3] = {sizeof(temp), entropy_len, additional_input_len};

    /* temp concatenates 0x01 || V */
    memcpy(&temp[1], state->value_v, sizeof(state->value_v) - 1);

    err = hash_df(data, data_len, state->value_v, CC3XX_DRBG_HASH_SEEDLEN * 8);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    data[0] = &byte0; data[1] = state->value_v; data[2] = NULL;
    data_len[0] = sizeof(byte0); data_len[1] = sizeof(state->value_v) - 1; data_len[2] = 0;

    err = hash_df(data, data_len, state->constant_c, CC3XX_DRBG_HASH_SEEDLEN * 8);
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    state->reseed_counter = 1;

    return err;
}

cc3xx_err_t cc3xx_drbg_hash_uninit(struct cc3xx_drbg_hash_state_t *state)
{
    cc3xx_secure_erase_buffer((uint32_t *)state, sizeof(struct cc3xx_drbg_hash_state_t)/4);
    return CC3XX_ERR_SUCCESS;
}
