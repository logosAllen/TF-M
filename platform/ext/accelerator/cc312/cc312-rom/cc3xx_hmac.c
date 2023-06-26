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
#include "cc3xx_hmac.h"

#define SHA256_BLOCK_SIZE (64)

/* Hardcode support for SHA-256 based HMAC only */
static const cc3xx_hash_alg_t alg = CC3XX_HASH_ALG_SHA256;

cc3xx_err_t cc3xx_hmac_set_key(
    struct cc3xx_hmac_state_t *state,
    const uint8_t *key,
    size_t key_size)
{
    const uint8_t ipad = 0x36;
    cc3xx_err_t err;
    size_t idx;

    if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS)
        goto out;

    /* hash a dummy value to avoid having a secret dependent branch with different timing */
    uint32_t scratch[SHA256_BLOCK_SIZE / sizeof(uint32_t)];
    const uint8_t *p_key = NULL;
    size_t key_length = 0;

    if (key_size > CC3XX_HMAC_BLOCK_SIZE) {
        /* hash the key to L bytes */
        err = cc3xx_hash_update(key, key_size);
        if (err != CC3XX_ERR_SUCCESS) {
            goto out;
        }
        p_key = (const uint8_t *)scratch;
        key_length = SHA256_OUTPUT_SIZE;
    } else {
        /* hash some random values */
        err = cc3xx_hash_update((const uint8_t *)scratch, sizeof(scratch));
        if (err != CC3XX_ERR_SUCCESS) {
            goto out;
        }
        p_key = key;
        key_length = key_size;
    }

    cc3xx_hash_finish(scratch, sizeof(scratch));

    /* K ^ ipad */
    for (idx = 0; idx < key_length; idx++) {
        state->key[idx] = p_key[idx] ^ ipad;
    }

    memset(&state->key[key_length], ipad, CC3XX_HMAC_BLOCK_SIZE - key_length);

    /* H(K ^ ipad) */
    if ((err = cc3xx_hash_init(alg)) != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    err = cc3xx_hash_update(state->key, CC3XX_HMAC_BLOCK_SIZE);

out:
    if (err == CC3XX_ERR_SUCCESS) {
        cc3xx_hash_get_state(&state->hash);
    }
    cc3xx_hash_uninit();
    return err;
}

cc3xx_err_t cc3xx_hmac_update(
    struct cc3xx_hmac_state_t *state,
    const uint8_t *data,
    size_t data_length)
{
    cc3xx_err_t err;

    cc3xx_hash_set_state(&state->hash);

    /* H(K ^ ipad | data)*/
    err = cc3xx_hash_update(data, data_length);

    if (err == CC3XX_ERR_SUCCESS) {
        cc3xx_hash_get_state(&state->hash);
    }
    cc3xx_hash_uninit();
    return err;
}

cc3xx_err_t cc3xx_hmac_finish(
    struct cc3xx_hmac_state_t *state,
    uint32_t *tag,
    size_t tag_size)
{
    uint32_t scratch[SHA256_OUTPUT_SIZE/4];
    const uint8_t ixopad = 0x36 ^ 0x5c; /* ipad ^ opad */
    cc3xx_err_t err;
    size_t idx;

    assert(tag_size >= SHA256_OUTPUT_SIZE);

    cc3xx_hash_set_state(&state->hash);

    /* Produce H(K ^ ipad | data) */
    cc3xx_hash_finish(scratch, sizeof(scratch));

    /* K ^ opad */
    for (idx = 0; idx < CC3XX_HMAC_BLOCK_SIZE; idx++) {
        state->key[idx] ^= ixopad;
    }

    /* H( K ^ opad | H(K ^ ipad | data)) */
    err = cc3xx_hash_init(alg);
    if (err != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    err = cc3xx_hash_update(state->key, CC3XX_HMAC_BLOCK_SIZE);
    if (err != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    err = cc3xx_hash_update((const uint8_t *)scratch, sizeof(scratch));
    if (err != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    cc3xx_hash_finish(tag, tag_size);

out:
    if (err == CC3XX_ERR_SUCCESS) {
        cc3xx_hash_get_state(&state->hash);
    }
    cc3xx_hash_uninit();
    return err;
}
