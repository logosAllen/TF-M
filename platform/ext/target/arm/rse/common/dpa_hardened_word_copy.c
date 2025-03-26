/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>

#include "dpa_hardened_word_copy.h"

#include "device_definition.h"
#include "cc3xx_rng.h"
#include "cc3xx_stdlib.h"

#define MAX_CHUNK_WORD_SIZE (32)

static inline uint32_t round_up(uint32_t num, uint32_t boundary)
{
    return ((num + boundary - 1) / boundary) * boundary;
}

void dpa_hardened_word_copy(volatile uint32_t *dst,
                            volatile const uint32_t *src, size_t word_count)
{
    uint8_t permutation_buf[MAX_CHUNK_WORD_SIZE];
    size_t idx;

    /* Pre-erase output buffer with random values as a DPA countermeasure */
    cc3xx_secure_erase_buffer((uint32_t *)dst, word_count);

    /* Initializes the permutation buffer */
    for (idx = 0; idx < word_count; idx++) {
        permutation_buf[idx] = idx;
    }

    cc3xx_lowlevel_rng_get_random_permutation(permutation_buf, word_count,
                                              CC3XX_RNG_FAST);

    if (word_count > MAX_CHUNK_WORD_SIZE) {
        size_t chunk_amount = round_up(word_count, MAX_CHUNK_WORD_SIZE) / MAX_CHUNK_WORD_SIZE;
        if (chunk_amount > MAX_CHUNK_WORD_SIZE) {
            chunk_amount = MAX_CHUNK_WORD_SIZE;
        }
        size_t chunk_size = round_up(word_count, chunk_amount) / chunk_amount;

        kmu_random_delay(&KMU_DEV_S, KMU_DELAY_LIMIT_32_CYCLES);

        for (idx = 0; idx < chunk_amount; idx++) {
            size_t copy_start = permutation_buf[idx] * chunk_size;
            size_t copy_size = copy_start + chunk_size < word_count ? chunk_size
                                                                    : word_count - copy_start;

            dpa_hardened_word_copy(dst + copy_start, src + copy_start, copy_size);
        }
    } else {
        for(idx = 0; idx < word_count; idx++) {
            kmu_random_delay(&KMU_DEV_S, KMU_DELAY_LIMIT_32_CYCLES);

            dst[permutation_buf[idx]] = src[permutation_buf[idx]];
        }
    }
}
