/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_HASH_H
#define CC3XX_HASH_H

#include "cc3xx_error.h"
#include "cc3xx_dma.h"

#include <stdint.h>
#include <stddef.h>

#define SHA1_OUTPUT_SIZE 20
#define SHA224_OUTPUT_SIZE 28
#define SHA256_OUTPUT_SIZE 32

typedef enum {
    CC3XX_HASH_ALG_SHA1  =  0b0001U,
    CC3XX_HASH_ALG_SHA224 = 0b1010U,
    CC3XX_HASH_ALG_SHA256 = 0b0010U,
} cc3xx_hash_alg_t;

struct cc3xx_hash_state_t {
    cc3xx_hash_alg_t alg;
    uint64_t curr_len;
    uint32_t hash_h[8];
    struct cc3xx_dma_state_t dma_state;
};

#ifdef __cplusplus
extern "C" {
#endif

cc3xx_err_t cc3xx_hash_init(cc3xx_hash_alg_t alg);
cc3xx_err_t cc3xx_hash_update(const uint8_t *buf, size_t length);
void cc3xx_hash_get_state(struct cc3xx_hash_state_t *state);
void cc3xx_hash_set_state(const struct cc3xx_hash_state_t *state);
cc3xx_err_t cc3xx_hash_finish(uint32_t *res, size_t length);
void cc3xx_hash_uninit(void);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_HASH_H */
