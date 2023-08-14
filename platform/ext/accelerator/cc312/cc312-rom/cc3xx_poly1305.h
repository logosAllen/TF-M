/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_POLY1305_H
#define CC3XX_POLY1305_H

#include "cc3xx_error.h"
#include "cc3xx_pka.h"

#include <stdint.h>
#include <stddef.h>

#define POLY1305_TAG_LEN 16
#define POLY1305_BLOCK_SIZE 16
#define POLY1305_KEY_SIZE 16
#define POLY1305_PKA_REG_SIZE 20

#ifdef __cplusplus
extern "C" {
#endif

struct cc3xx_poly1305_state_t {
    struct cc3xx_pka_state_t pka_state;

    cc3xx_pka_reg_id_t key_r_reg;
    cc3xx_pka_reg_id_t key_s_reg;
    cc3xx_pka_reg_id_t accumulator_reg;
    cc3xx_pka_reg_id_t data_input_reg;
    cc3xx_pka_reg_id_t mask_reg;

    uint32_t key_r[POLY1305_PKA_REG_SIZE / sizeof(uint32_t)];
    uint32_t key_s[POLY1305_PKA_REG_SIZE / sizeof(uint32_t)];
    uint32_t accumulator[POLY1305_PKA_REG_SIZE / sizeof(uint32_t)];

    uint32_t block_buf[POLY1305_BLOCK_SIZE / sizeof(uint32_t)];
    size_t block_buf_size_in_use;
};

void cc3xx_poly1305_init(uint32_t *poly_key_r, uint32_t *poly_key_s);

void cc3xx_poly1305_update(const uint8_t *buf, size_t length);

void cc3xx_poly1305_get_state(struct cc3xx_poly1305_state_t *state);

void cc3xx_poly1305_set_state(const struct cc3xx_poly1305_state_t *state);

void cc3xx_poly1305_finish(uint32_t *tag);

void cc3xx_poly1305_uninit(void);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_POLY1305_H */
