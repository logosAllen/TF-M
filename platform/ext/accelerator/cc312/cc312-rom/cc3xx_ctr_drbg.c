/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <stdint.h>
#include <string.h>
#include "cc3xx_endian_helpers.h"
#include "cc3xx_ctr_drbg.h"

#if 0
#include <stdio.h>
static void BufferToString1(const uint8_t *buf, size_t len, unsigned char *str)
{
    for (int i=0; i<len; i++){
        sprintf(str, "%02x", buf[i]);
        str += 2;
    }
    str[0] = '\0';
}

char TempString[2 * (250) + 1];

#define SET_CONDITIONAL(res, a, b, p) \
    res = (((a)*(p)) | ((b)*(!(p))))

/* acc = acc - val, assumes BE */
static uint32_t long_sub(uint8_t *acc, const uint8_t *val,
                         size_t acc_size, size_t val_size)
{
	uint32_t borrow = 0;
	for (size_t i = 0; i < acc_size; ++i) {
		uint8_t diff = acc[acc_size - 1 - i] - (i < val_size ? val[val_size - 1 - i] : 0) - borrow;
		uint8_t val = (diff > acc[acc_size - 1 - i]); /* 1 if there has been an underflow */
        /* in case diff == left[i], it might be that there was an underflow if
         * right[i] = 0xFF and borrow = 1, but no underflow if right[i] = 0x00
         * and borrow = 0, i.e. the indication of underflow is indeed the value of
         * borrow
         */
		SET_CONDITIONAL(borrow, val, borrow, (diff != acc[acc_size - 1 - i]));
		acc[acc_size - 1 - i] = diff;
	}
	return borrow;
}
#endif

/* acc = acc + 1, assumes BE overall, acc must be a multiple of 4 bytes */
static uint32_t long_inc(uint32_t *acc, size_t acc_size)
{
    size_t i = 0;
    uint32_t sum = (is_big_endian() ? acc[acc_size/4 - 1] : bswap_32(acc[acc_size/4 - 1])) + 0x1UL;
    uint32_t carry = (sum < (is_big_endian() ? acc[acc_size/4 - 1] : bswap_32(acc[acc_size/4 - 1])));
    acc[acc_size/4 - 1] = is_big_endian() ? sum : bswap_32(sum);
    for (i = 1; i < acc_size/4; ++i) { /* Assumes BE encoding */
        sum = (is_big_endian() ? acc[acc_size/4 - 1 - i] : bswap_32(acc[acc_size/4 - 1 - i])) + carry;
        carry = (sum < (is_big_endian() ? acc[acc_size/4 - 1 - i] : bswap_32(acc[acc_size/4 - 1 - i]))); /* 1 if there has been an overflow */
        acc[acc_size/4 - 1 - i] = is_big_endian() ? sum : bswap_32(sum);
    }
    return carry;
}

/* acc = acc - 1, assumes BE overall, acc must be a multiple of 4 bytes */
static uint32_t long_dec(uint32_t *acc, size_t acc_size)
{
    size_t i = 0;
    uint32_t diff = (is_big_endian() ? acc[acc_size/4 - 1] : bswap_32(acc[acc_size/4 - 1])) - 0x1UL;
    uint32_t borrow = (diff > (is_big_endian() ? acc[acc_size/4 - 1] : bswap_32(acc[acc_size/4 - 1])));
    acc[acc_size/4 - 1] = is_big_endian() ? diff : bswap_32(diff);
    for (i = 1; i < acc_size/4; ++i) { /* Assumes BE encoding */
        diff = (is_big_endian() ? acc[acc_size/4 - 1 - i] : bswap_32(acc[acc_size/4 - 1 - i])) - borrow;
        borrow = (diff > (is_big_endian() ? acc[acc_size/4 - 1 - i] : bswap_32(acc[acc_size/4 - 1 - i]))); /* 1 if there has been an underflow */
        acc[acc_size/4 - 1 - i] = is_big_endian() ? diff : bswap_32(diff);
    }
    return borrow;
}

/**
 * @brief Produces seedlen bits of data through the underlying block
 *        cipher (AES) set in CTR mode, and uses the produced data to update
 *        the values of (Key, V) to be used as a state
 *
 * @param state A pointer to a state structure
 * @param data provided data for the update process
 * @param data_len Length of the update operation, must be exactly equal to seedlen bits
 * @return cc3xx_err_t
 */
static cc3xx_err_t cc3xx_ctr_drbg_update(
    struct cc3xx_ctr_drbg_state_t *state,
    const uint8_t *data, const size_t data_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;
    uint8_t temp[CC3XX_CTR_DRBG_SEEDLEN];
    
    (void)long_inc((uint32_t *)state->v, sizeof(state->v));

    if ((err = cc3xx_aes_init(CC3XX_AES_DIRECTION_ENCRYPT, CC3XX_AES_MODE_CTR, CC3XX_AES_KEY_ID_USER_KEY,
                              (const uint32_t *)state->k, sizeof(state->k),
                              (const uint32_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    cc3xx_aes_set_output_buffer(temp, sizeof(temp));

    if ((err = cc3xx_aes_update(data, data_len)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if ((err = cc3xx_aes_finish(NULL)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    memcpy(state->k, temp, CC3XX_CTR_DRBG_KEYLEN);
    memcpy(state->v, &temp[16], CC3XX_CTR_DRBG_BLOCKLEN);

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_ctr_drbg_instantiate(
    struct cc3xx_ctr_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *nonce, size_t nonce_len,
    const uint8_t *personalization, size_t personalization_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    /* Assumes entropy is full entropy to CC3XX_CTR_DRBG_SEEDLEN, i.e. 256 bits, so don't require
     * to derive additional bits through the derivation function using the nonce */
    if (nonce || nonce_len) {
        err = CC3XX_ERR_INVALID_DATA;
        goto wrap_up;
    }

    /* It assumes that personlization has been padded to CC3XX_CTR_DRBG_SEEDLEN with zeros by the caller */
    if (entropy_len != CC3XX_CTR_DRBG_SEEDLEN || (personalization && personalization_len != CC3XX_CTR_DRBG_SEEDLEN)) {
        err = CC3XX_ERR_INVALID_INPUT_LENGTH;
        goto wrap_up;
    }

    uint8_t seed_material[CC3XX_CTR_DRBG_SEEDLEN], *p_in = (uint8_t *)entropy;
    if (personalization) {
        memcpy(seed_material, entropy, entropy_len);
        for (int i = 0; i < entropy_len; i++)
            seed_material[i] ^= personalization[i];
        p_in = seed_material;
    }

    memset(state->k, 0, sizeof(state->k));
    memset(state->v, 0, sizeof(state->v));

    if ((err = cc3xx_ctr_drbg_update(state, p_in, entropy_len)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter = 1;

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_ctr_drbg_generate(
    struct cc3xx_ctr_drbg_state_t *state,
    size_t len_bits, uint8_t *returned_bits,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    if (state->reseed_counter == UINT32_MAX) {
        /* When we reach 2^32 invocations we must reseed */
        err = CC3XX_ERR_DRBG_RESEED_REQUIRED;
        goto wrap_up;
    }

    if (additional_input && additional_input_len != CC3XX_CTR_DRBG_SEEDLEN) {
        err = CC3XX_ERR_INVALID_INPUT_LENGTH;
        goto wrap_up;
    }

    /* Add the constraints to align the output to bytes instead of bit sizes */
    if (len_bits % 8) {
        err = CC3XX_ERR_INVALID_OUTPUT_LENGTH;
        goto wrap_up;
    }

    const uint8_t all_zeros[CC3XX_CTR_DRBG_SEEDLEN] = {0}, *p_additional_input = all_zeros;
    if (additional_input) {
        if ((err = cc3xx_ctr_drbg_update(state, additional_input, additional_input_len)) != CC3XX_ERR_SUCCESS)
            goto wrap_up;
        p_additional_input = additional_input;
    }

    (void)long_inc((uint32_t *)state->v, sizeof(state->v));

    if ((err = cc3xx_aes_init(CC3XX_AES_DIRECTION_ENCRYPT, CC3XX_AES_MODE_CTR, CC3XX_AES_KEY_ID_USER_KEY,
                              (const uint32_t *)state->k, sizeof(state->k),
                              (const uint32_t *)state->v, sizeof(state->v))) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    cc3xx_aes_set_output_buffer(returned_bits, len_bits/8);

    uint8_t temp[CC3XX_CTR_DRBG_SEEDLEN]; size_t partial_block_len = 0;
    size_t produced_bits = 0;
    while (produced_bits < len_bits) {
        if ((err = cc3xx_aes_update(all_zeros, sizeof(all_zeros))) != CC3XX_ERR_SUCCESS)
            goto wrap_up;

        produced_bits += (CC3XX_CTR_DRBG_SEEDLEN*8);

        if (len_bits - produced_bits < CC3XX_CTR_DRBG_SEEDLEN*8) {
            cc3xx_aes_set_output_buffer(temp, sizeof(temp));
            partial_block_len = len_bits - produced_bits;
        }
    }

    if ((err = cc3xx_aes_finish(NULL)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    if (partial_block_len)
        memcpy(&returned_bits[len_bits/8 - partial_block_len], temp, partial_block_len);

    /* We need to get the value of the counter back from the AES subsystem as it's required in update() */
    struct cc3xx_aes_state_t c;
    cc3xx_aes_get_state(&c);
    memcpy(state->v, c.ctr, sizeof(state->v));
    (void)long_dec((uint32_t *)state->v, sizeof(state->v));

    /* Update for back tracking resistance */
    if ((err = cc3xx_ctr_drbg_update(state, p_additional_input, CC3XX_CTR_DRBG_SEEDLEN)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter++;

wrap_up:
    return err;
}

cc3xx_err_t cc3xx_ctr_drbg_reseed(
    struct cc3xx_ctr_drbg_state_t *state,
    const uint8_t *entropy, size_t entropy_len,
    const uint8_t *additional_input, size_t additional_input_len)
{
    cc3xx_err_t err = CC3XX_ERR_GENERIC_ERROR;

    /* It assumes that additional_input has been padded to CC3XX_CTR_DRBG_SEEDLEN with zeros by the caller */
    if (entropy_len != CC3XX_CTR_DRBG_SEEDLEN || (additional_input && additional_input_len != CC3XX_CTR_DRBG_SEEDLEN)) {
        err = CC3XX_ERR_INVALID_INPUT_LENGTH;
        goto wrap_up;
    }

    uint8_t seed_material[CC3XX_CTR_DRBG_SEEDLEN], *p_in = (uint8_t *)entropy;
    if (additional_input) {
        memcpy(seed_material, entropy, entropy_len);
        for (int i = 0; i < entropy_len; i++)
            seed_material[i] ^= additional_input[i];
        p_in = seed_material;
    }

    if ((err = cc3xx_ctr_drbg_update(state, p_in, entropy_len)) != CC3XX_ERR_SUCCESS)
        goto wrap_up;

    state->reseed_counter = 1;

wrap_up:
    return err;
}
