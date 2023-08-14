/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_PKA_H
#define CC3XX_PKA_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define CC3XX_PKA_REG_AMOUNT 32
#define CC3XX_PKA_REG_N 0
#define CC3XX_PKA_REG_NP 1

#ifdef __cplusplus
extern "C" {
#endif

enum cc3xx_pka_op_size_t {
    CC3XX_PKA_OP_SIZE_N = 0,
    CC3XX_PKA_OP_SIZE_REGISTER = 1,
};

struct cc3xx_pka_state_t {
    uint32_t reg_size;
    size_t reg_next_free;

    /* Don't need to check that the last 2 registers are in use, since only
     * hardware writes those.
     */
    bool reg_in_use[CC3XX_PKA_REG_AMOUNT - 2];
};

typedef uint32_t cc3xx_pka_reg_id;

void cc3xx_pka_init(uint32_t size);

cc3xx_pka_reg_id cc3xx_pka_allocate_reg();

void cc3xx_pka_write_reg(cc3xx_pka_reg_id id, const uint32_t *data, size_t len);

void cc3xx_pka_read_reg(cc3xx_pka_reg_id id, uint32_t *data, size_t len);


void cc3xx_pka_set_modulus(const uint32_t *N, size_t N_len,
                           const uint32_t *Np, size_t Np_len);

void cc3xx_pka_get_state(struct cc3xx_pka_state_t *state, uint32_t save_reg_am,
                         cc3xx_pka_reg_id *save_reg_list,
                         uint32_t **save_reg_ptr_list,
                         const size_t *save_reg_size_list);

void cc3xx_pka_set_state(const struct cc3xx_pka_state_t *state,
                         uint32_t load_reg_am, cc3xx_pka_reg_id *load_reg_list,
                         const uint32_t **load_reg_ptr_list,
                         const size_t *load_reg_size_list);

void cc3xx_pka_uninit(void);

uint32_t cc3xx_pka_get_bit_size(cc3xx_pka_reg_id r0);

uint32_t cc3xx_pka_set_to_power_of_two(cc3xx_pka_reg_id r0, uint32_t power);

void cc3xx_pka_add(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_add_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      int32_t imm, cc3xx_pka_reg_id res);

void cc3xx_pka_sub(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_sub_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      int32_t imm, cc3xx_pka_reg_id res);

void cc3xx_pka_neg(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id res);

void cc3xx_pka_mod_add(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_add_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                          int32_t imm, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_sub(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_sub_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                          int32_t imm, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_neg(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id res);

void cc3xx_pka_and(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_and_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      uint32_t mask, cc3xx_pka_reg_id res);

bool cc3xx_pka_test_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                        uint32_t idx);

void cc3xx_pka_clear_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                         uint32_t idx, cc3xx_pka_reg_id res);

void cc3xx_pka_clear(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0);

void cc3xx_pka_or(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                  cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_or_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                     uint32_t mask, cc3xx_pka_reg_id res);

void cc3xx_pka_copy(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                    cc3xx_pka_reg_id res);

void cc3xx_pka_set_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       uint32_t idx, cc3xx_pka_reg_id res);

void cc3xx_pka_xor(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_xor_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      uint32_t mask, cc3xx_pka_reg_id res);

void cc3xx_pka_flip_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                        uint32_t idx, cc3xx_pka_reg_id res);

bool cc3xx_pka_are_equal(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                         cc3xx_pka_reg_id r1);

bool cc3xx_pka_less_than(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                         cc3xx_pka_reg_id r1);

bool cc3xx_pka_less_than_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                            int32_t imm);

bool cc3xx_pka_greater_than(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                            cc3xx_pka_reg_id r1);

bool cc3xx_pka_greater_than_si(enum cc3xx_pka_op_size_t size,
                               cc3xx_pka_reg_id r0, int32_t imm);

void cc3xx_pka_shift_right_fill_0_ui(enum cc3xx_pka_op_size_t size,
                                     cc3xx_pka_reg_id r0, uint32_t shift,
                                     cc3xx_pka_reg_id res);

void cc3xx_pka_shift_right_fill_1_ui(enum cc3xx_pka_op_size_t size,
                                     cc3xx_pka_reg_id r0, uint32_t shift,
                                     cc3xx_pka_reg_id res);

void cc3xx_pka_shift_left_fill_0_ui(enum cc3xx_pka_op_size_t size,
                                    cc3xx_pka_reg_id r0, uint32_t shift,
                                    cc3xx_pka_reg_id res);

void cc3xx_pka_shift_left_fill_1_ui(enum cc3xx_pka_op_size_t size,
                                    cc3xx_pka_reg_id r0, uint32_t shift,
                                    cc3xx_pka_reg_id res);

void cc3xx_pka_mul_low_half(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                            cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_mul_high_half(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                             cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_div(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id quotient,
                   cc3xx_pka_reg_id remainder);

void cc3xx_pka_mod_mul(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_exp(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res);

void cc3xx_pka_mod_inv(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id res);
#ifdef __cplusplus
}
#endif

#endif /* CC3XX_PKA_H */
