/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_pka.h"

#include "cc3xx_dev.h"

#include <stdbool.h>
#include <assert.h>
#include <stdint.h>
#include <string.h>

#define PKA_WORD_SIZE  8
#define PKA_WORD_BIT_SIZE  (PKA_WORD_SIZE * 8)
#define PKA_SRAM_SIZE 0x1800 /* 6KiB */

/* Because of how the hardware works, the maximum an operation can overflow by
 * is PKA_WORD_SIZE + 1 bytes before it is reduced, so we allocate all registers
 * with this much overflow.
 */
#define PKA_MAX_OVERFLOW_SIZE     (PKA_WORD_SIZE + 1)
#define PKA_MAX_OVERFLOW_BIT_SIZE (PKA_MAX_OVERFLOW_SIZE * 8)

/* Signed immediates use a two's complement encoding in 5 bits */
#define PKA_MAX_SIGNED_IMMEDIATE 15
#define PKA_MIN_SIGNED_IMMEDIATE (-16)

#define PKA_MAX_UNSIGNED_IMMEDIATE 31

#define PKA_REG_TEMP_0 30
#define PKA_REG_TEMP_1 31

/* Allocate user registers starting at 2 and ending at 29 */
static uint32_t pka_reg_am_max;

static struct cc3xx_pka_state_t pka_state;

/* Where an opcode claims it performs multiple operations, that is achieved by
 * using immediate or zero operands, not by any actual switching of the
 * operation being performed.
 */
enum cc3xx_pka_operation_t {
    CC3XX_PKA_OPCODE_TERMINATE = 0x0,
    CC3XX_PKA_OPCODE_ADD_INC = 0x4, /* INC is add immediate */
    CC3XX_PKA_OPCODE_SUB_DEC_NEG = 0x5, /* DEC is add immediate */
    CC3XX_PKA_OPCODE_MODADD_MODINC = 0x6,
    CC3XX_PKA_OPCODE_MODSUB_MODDEC_MODNEG = 0x7,
    CC3XX_PKA_OPCODE_AND_TST0_CLR0 = 0x8,
    CC3XX_PKA_OPCODE_OR_COPY_SET0 = 0x9,
    CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE = 0xA,
    CC3XX_PKA_OPCODE_SHR0 = 0xC,
    CC3XX_PKA_OPCODE_SHR1 = 0xD,
    CC3XX_PKA_OPCODE_SHL0 = 0xE,
    CC3XX_PKA_OPCODE_SHL1 = 0xF,
    CC3XX_PKA_OPCODE_MULLOW = 0x10,
    CC3XX_PKA_OPCODE_MODMUL = 0x11,
    CC3XX_PKA_OPCODE_MODMULN = 0x12,
    CC3XX_PKA_OPCODE_MODEXP = 0x13,
    CC3XX_PKA_OPCODE_DIV = 0x14,
    /* Opcodes below here are not documented in the TRM. */
    CC3XX_PKA_OPCODE_MODINV = 0x15,
    CC3XX_PKA_OPCODE_MODDIV = 0x16,
    CC3XX_PKA_OPCODE_MULHIGH = 0x17U,
    CC3XX_PKA_OPCODE_MODMLAC = 0x18U,
    CC3XX_PKA_OPCODE_MODMLACNR = 0x19U,
    CC3XX_PKA_OPCODE_SEPINT = 0x1AU,
    CC3XX_PKA_OPCODE_REDUCTION = 0x1BU,
};

#ifdef CC3XX_PKA_DEBUG_ENABLE
uint32_t pka_mem[1024 * 6 / sizeof(uint32_t)] = {0};
uint32_t pka_reg_offsets[CC3XX_PKA_REG_AMOUNT];
uint32_t pka_reg_print_buf[1024];

void pka_mem_dump(void)
{
    size_t idx;
    P_CC3XX->pka.pka_sram_raddr = 0;
    while(!P_CC3XX->pka.pka_done) {}

    while(!P_CC3XX->pka.pka_pipe_rdy){}
    P_CC3XX->pka.opcode = 0;
    while(!P_CC3XX->pka.pka_done){}

    for (idx = 0; idx < sizeof(pka_mem) / sizeof(uint32_t); idx++) {
        pka_mem[idx] = P_CC3XX->pka.pka_sram_rdata;
    }

    for (idx = 0; idx < CC3XX_PKA_REG_AMOUNT; idx++) {
        pka_reg_offsets[idx] = P_CC3XX->pka.memory_map[idx];
    }
}


void pka_debug_print(cc3xx_pka_reg_id res)
{
    printf(", [output] ");
    printf("r%d = ", res);
    cc3xx_pka_read_reg(res, pka_reg_print_buf, pka_state.reg_size);
    for (int I = 0; I < pka_state.reg_size / 4; I++) {
        printf("%08X", pka_reg_print_buf[I]);
    }
}
#endif /* CC3XX_PKA_DEBUG_ENABLE */

static inline uint32_t pka_addr_from_byte_addr(uint32_t offset)
{
    return offset / sizeof(uint32_t);
}

static inline uint32_t pad_to_pka_word_size(uint32_t byte_size)
{
    /* round up to the nearest PKA word */
    return (((byte_size + PKA_WORD_SIZE - 1) / PKA_WORD_SIZE) * PKA_WORD_SIZE);
}

static void pka_init_from_state(const struct cc3xx_pka_state_t *state)
{
    uint32_t idx;

    P_CC3XX->misc.pka_clk_enable = 1;
    P_CC3XX->pka.pka_sw_reset = 1;

    /* The TRM says that this register is a byte-size, but it is in fact a
     * bit-size.
     */
    P_CC3XX->pka.pka_l[CC3XX_PKA_OP_SIZE_REGISTER] = state->reg_size * 8;

    pka_reg_am_max = PKA_SRAM_SIZE / state->reg_size;
    if (pka_reg_am_max >= PKA_REG_TEMP_0) {
        pka_reg_am_max = PKA_REG_TEMP_0 - 1;
    }

    assert((state->reg_size & ((PKA_WORD_SIZE) - 1)) == 0);
    assert(state->reg_size >= (PKA_WORD_SIZE));

    /* We need to allocate 4 special registers (and have at least 1 left for an
     * operation).
     */
    assert(pka_reg_am_max > 4);

    /* Allocate n-2 of the registers contiguously */
    for (idx = 0; idx < pka_reg_am_max - 2; idx++) {
        P_CC3XX->pka.memory_map[idx] = pka_addr_from_byte_addr(state->reg_size * idx);
    }

    /* Then allocate the last two register slots to the two temporary registers
     */
    P_CC3XX->pka.memory_map[PKA_REG_TEMP_0] = pka_addr_from_byte_addr(state->reg_size * idx);
    idx += 1;
    P_CC3XX->pka.memory_map[PKA_REG_TEMP_1] = pka_addr_from_byte_addr(state->reg_size * idx);

    /* We don't count the temporary registers in reg_am_max, since it's used for
     * verifying parameters of functions, and these should never be used as
     * parameters */
    pka_reg_am_max -= 2;
}

void cc3xx_pka_init(uint32_t size)
{
    cc3xx_pka_uninit();

    /* Minimum size is 16 bytes (128 bits), but just transparently increase it
     * if needed
     */
    if (size < 16) {
        size = 16;
    }

    pka_state.reg_size = pad_to_pka_word_size(size + PKA_MAX_OVERFLOW_SIZE);

    pka_init_from_state(&pka_state);
}

cc3xx_pka_reg_id cc3xx_pka_allocate_reg(void)
{
    cc3xx_pka_reg_id reg_id = 0;
    size_t idx;

    for (idx = CC3XX_PKA_REG_NP + 1; idx < pka_reg_am_max; idx++) {
        if (!pka_state.reg_in_use[idx]) {
            reg_id = idx;
            break;
        }
    }

    assert(idx != pka_reg_am_max);
    assert(reg_id != 0);

    pka_state.reg_in_use[reg_id] = true;

    cc3xx_pka_clear(CC3XX_PKA_OP_SIZE_REGISTER, reg_id);

    return reg_id;
}

void cc3xx_pka_free_reg(cc3xx_pka_reg_id reg_id)
{
    assert(reg_id <= pka_reg_am_max);
    assert(pka_state.reg_in_use[reg_id]);

    pka_state.reg_in_use[reg_id] = false;
}

void cc3xx_pka_write_key_to_reg(uint32_t reg_id, const uint32_t *data, size_t len)
{
#ifdef CC3XX_CONFIG_DPA_MITIGATIONS_ENABLE

#else
    cc3xx_pka_write_reg(reg_id, data, len);
#endif

}

void cc3xx_pka_write_reg(cc3xx_pka_reg_id reg_id, const uint32_t *data, size_t len)
{
    size_t idx;

    /* Check alignment */
    assert((len & (sizeof(uint32_t) - 1)) == 0);

    /* Check slot */
    assert(reg_id < pka_reg_am_max);
    assert(pka_state.reg_in_use[reg_id]);
    assert(len <= pka_state.reg_size);

    /* Wait for any outstanding operations to finish before performing reads or
     * writes on the PKA SRAM
     */
    while(!P_CC3XX->pka.pka_done){}

    /* The PKA registers can be remapped by the hardware (by swapping value
     * values of the memory_map registers), so we need to read the memory_map
     * register to find the correct address.
     */
    P_CC3XX->pka.pka_sram_addr = P_CC3XX->pka.memory_map[reg_id];
    while(!P_CC3XX->pka.pka_done) {}

    /* Write data */
    for (idx = 0; idx < len / sizeof(uint32_t); idx++) {
        /* printf("Writing %08X to word %d\r\n", data[idx], idx); */
        P_CC3XX->pka.pka_sram_wdata = data[idx];
        while(!P_CC3XX->pka.pka_done) {}
    }

    /* Zero the rest of the register */
    for (; idx < pka_state.reg_size / sizeof(uint32_t); idx++) {
        /* printf("Writing 0 to word %d\r\n", idx); */
        P_CC3XX->pka.pka_sram_wdata = 0;
        while(!P_CC3XX->pka.pka_done) {}
    }
}

void cc3xx_pka_read_reg(cc3xx_pka_reg_id reg_id, uint32_t *data, size_t len)
{
    size_t idx;

    /* Check alignment */
    assert((len & (sizeof(uint32_t) - 1)) == 0);

    /* Check slot */
    assert(reg_id < pka_reg_am_max);
    assert(pka_state.reg_in_use[reg_id]);
    assert(len <= pka_state.reg_size);

    /* Wait for any outstanding operations to finish before performing reads or
     * writes on the PKA SRAM
     */
    while(!P_CC3XX->pka.pka_done){}

    /* The PKA registers can be remapped by the hardware (by swapping value
     * values of the memory_map registers), so we need to read the memory_map
     * register to find the correct address.
     */
    P_CC3XX->pka.pka_sram_raddr = P_CC3XX->pka.memory_map[reg_id];
    while(!P_CC3XX->pka.pka_done) {}

    /* Read data */
    for (idx = 0; idx < len / sizeof(uint32_t); idx++) {
         data[idx] = P_CC3XX->pka.pka_sram_rdata;
    }
}

/* Calculate the Barrett Tag (https://en.wikipedia.org/wiki/Barrett_reduction)
 * to enable reduction modulo N. If this tag is not calulated, reduction
 * operations will fail. doi:10.1007/3-540-47721-7_24 is good reference.
 *
 * We are attempting to calculate 2^k / N. In the reference the value k = 2 * n
 * where n is the bit-length of N is chosen due to the max value to be reduced
 * being representable in 2 * n bits. In the previous driver, instead k = n + 64
 * (which is the PKA word size), which means the max value to be reduced must be
 * representable in n + 64 bits. It is assumed, but not certain, that this holds
 * because of how the reduction in hardware is being calculated.
 */
static inline void calc_Np(void)
{
    cc3xx_pka_reg_id r0 = cc3xx_pka_allocate_reg();
    cc3xx_pka_reg_id r1 = cc3xx_pka_allocate_reg();
    uint32_t N_bit_size = cc3xx_pka_get_bit_size(CC3XX_PKA_REG_N);
    uint32_t power;

    /* If N is large, we perform a special-case operation to avoid having to
     * generate 2^n, which may be large. In this case, we first divide N by
     * 2^(N_bit_size2 * PKA_WORD_BIT_SIZE) (though it is unclear why this
     * particular number is chosen) and then divide the constant 2^(3 *
     * PKA_WORD_SIZE) by the result, meaning the largest number we need to
     * synthesize in a register is 2^(3 * PKA_WORD_BIT_SIZE). It is unclear why
     * 2 * PKA_WORD_SIZE is the boundary of this optimization.
     */
    if (N_bit_size > PKA_MAX_OVERFLOW_BIT_SIZE * 2) {
        power = PKA_MAX_OVERFLOW_BIT_SIZE * 3;
        cc3xx_pka_set_to_power_of_two(r0, power);

        power = N_bit_size - PKA_MAX_OVERFLOW_BIT_SIZE;
        cc3xx_pka_set_to_power_of_two(r1, power);

        /* Use Np reg to hold unneeded remainder, to save an allocation */
        cc3xx_pka_div(CC3XX_PKA_OP_SIZE_REGISTER, CC3XX_PKA_REG_N, r1, r1,
                      CC3XX_PKA_REG_NP);
        /* Ceiling */
        cc3xx_pka_add_si(CC3XX_PKA_OP_SIZE_REGISTER, r1, 1, r1);
        cc3xx_pka_div(CC3XX_PKA_OP_SIZE_REGISTER, r0, r1, CC3XX_PKA_REG_NP, r0);
    } else {
        /* set r0 to 2^(N_bit_size + PKA_WORD_SIZE - 1) */
        power = N_bit_size + PKA_MAX_OVERFLOW_BIT_SIZE - 1;
        cc3xx_pka_set_to_power_of_two(r0, power);
    }

    /* Finally, perform the division */
    cc3xx_pka_div(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N,
                  CC3XX_PKA_REG_NP, r1);

    cc3xx_pka_free_reg(r0);
    cc3xx_pka_free_reg(r1);
}

void cc3xx_pka_set_modulus(const uint32_t *N, size_t N_len,
                           const uint32_t *Np, size_t Np_len)
{
    assert(N != NULL);
    assert(N_len <= pka_state.reg_size);

    pka_state.reg_in_use[CC3XX_PKA_REG_N] = true;
    cc3xx_pka_write_reg(CC3XX_PKA_REG_N, N, N_len);

    P_CC3XX->pka.pka_l[CC3XX_PKA_OP_SIZE_N] = cc3xx_pka_get_bit_size(CC3XX_PKA_REG_N);

    pka_state.reg_in_use[CC3XX_PKA_REG_NP] = true;
    if (Np != NULL) {
        assert(Np_len <= pka_state.reg_size);
        cc3xx_pka_write_reg(CC3XX_PKA_REG_NP, Np, Np_len);
    } else {
        calc_Np();
    }
}


void cc3xx_pka_get_state(struct cc3xx_pka_state_t *state, uint32_t save_reg_am,
                         cc3xx_pka_reg_id *save_reg_list,
                         uint32_t **save_reg_ptr_list,
                         const size_t *save_reg_size_list)
{
    size_t idx;
    cc3xx_pka_reg_id reg_id;

    memcpy(state, &pka_state, sizeof(*state));

    for (idx = 0; idx < save_reg_am; idx++) {
        reg_id = save_reg_list[idx];
        assert(reg_id < pka_reg_am_max);
        assert(pka_state.reg_in_use[reg_id]);

        cc3xx_pka_read_reg(reg_id, save_reg_ptr_list[idx], save_reg_size_list[idx]);
    }
}

void cc3xx_pka_set_state(const struct cc3xx_pka_state_t *state,
                         uint32_t load_reg_am, cc3xx_pka_reg_id *load_reg_list,
                         const uint32_t **load_reg_ptr_list,
                         const size_t *load_reg_size_list)
{
    size_t idx;
    cc3xx_pka_reg_id reg_id;

    memcpy(&pka_state, state, sizeof(*state));

    pka_init_from_state(&pka_state);

    for (idx = 0; idx < load_reg_am; idx++) {
        reg_id = load_reg_list[idx];
        assert(reg_id < pka_reg_am_max);
        assert(pka_state.reg_in_use[reg_id]);

        cc3xx_pka_write_reg(reg_id, load_reg_ptr_list[idx], load_reg_size_list[idx]);
    }
}

void cc3xx_pka_uninit(void)
{
    memset(&pka_state, 0, sizeof(pka_state));

    P_CC3XX->misc.pka_clk_enable = 0;
}

static uint32_t opcode_construct(enum cc3xx_pka_operation_t op,
                                 enum cc3xx_pka_op_size_t size,
                                 bool r0_is_immediate, uint32_t r0,
                                 bool r1_is_immediate, uint32_t r1,
                                 bool discard_result, uint32_t res)
{
    uint32_t opcode = 0;

#ifdef CC3XX_PKA_DEBUG_ENABLE
    printf("[input 0]");
    if (r0_is_immediate) {
        printf("imm = %08X", r0);
    } else {
        printf("r%d = ", r0);
        cc3xx_pka_read_reg(r0, pka_reg_print_buf, pka_state.reg_size);
        for (int I = 0; I < pka_state.reg_size / 4; I++) {
            printf("%08X", pka_reg_print_buf[I]);
        }
    }

    if (r1_is_immediate || r1) {
        printf(", [input 1] ");
        if (r1_is_immediate) {
            printf("imm1 = %08X", r1);
        } else {
            printf("r%d = ", r1);
            cc3xx_pka_read_reg(r1, pka_reg_print_buf, pka_state.reg_size);
            for (int I = 0; I < pka_state.reg_size / 4; I++) {
                printf("%08X", pka_reg_print_buf[I]);
            }
        }
    }
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    /* The tag part of the opcode register is designed to be used to debug PKA
     * operations, but we don't use this functionality. For some of the opcodes
     * that aren't documented in the TRM, this is used as a third register
     * input.
     */
    /* opcode |= r3 & 0b11111; */

    /* The top bit of the output register select is a field which if set
     * prevents the operation writing the output register (or more accurately,
     * prevents the swapping of the virtual address of the output register and
     * the temporary register). The pka_status register is still set, so flags
     * such as the sign of the result can still be used.
     */
    if (!discard_result) {
        assert(res >= 0);
        assert(res < pka_reg_am_max);
        assert(pka_state.reg_in_use[res]);
        opcode |= (res & 0b11111) << 6;
    } else {
        opcode |= (discard_result & 0b1) << 11;
    }

    /* The top bit of the REG_A field is a toggle between being a register ID
     * and an immediate, and the lower 5 bits give us either a 0-31 register ID,
     * a -16-15 signed immediate or a 0-31 unsigned immediate depending on the
     * operation.
     */
    if (r1_is_immediate) {
        opcode |= (r1_is_immediate & 0b1) << 17;
    } else {
        assert(r1 >= 0);
        assert(r1 < pka_reg_am_max);
        assert(pka_state.reg_in_use[r1]);
    }
    opcode |= (r1 & 0b11111) << 12;

    /* The top bit of the REG_B field is a toggle between being a register ID
     * and an immediate, and the lower 5 bits give us either a 0-31 register ID,
     * a -16-15 signed immediate or a 0-31 unsigned immediate depending on the
     * operation.
     */
    if (r0_is_immediate) {
        opcode |= (r0_is_immediate & 0b1) << 23;
    } else {
        assert(r0 >= 0);
        assert(r0 <= pka_reg_am_max);
        assert(pka_state.reg_in_use[r0]);
    }
    opcode |= (r0 & 0b11111) << 18;

    /* Select which of the pka_l register is used for the bit-length of the
     * operation.
     */
    opcode |= (size & 0b111) << 24;

    /* Set the actual operation */
    opcode |= (op & 0b11111) << 27;

    return opcode;
}

uint32_t cc3xx_pka_get_bit_size(cc3xx_pka_reg_id r0)
{
    int32_t idx;
    uint32_t word;

    /* This isn't an operation that can use the PKA pipeline, so we need to wait
     * for the pipeline to be finished before reading the SRAM.
     */
    while(!P_CC3XX->pka.pka_done) {}

    for (idx = pka_state.reg_size - sizeof(uint32_t); idx >= 0;
         idx -= sizeof(uint32_t)) {
        P_CC3XX->pka.pka_sram_raddr = P_CC3XX->pka.memory_map[r0] +
                                      pka_addr_from_byte_addr(idx);
        while(!P_CC3XX->pka.pka_done) {}

        word = P_CC3XX->pka.pka_sram_rdata;

        if (word) {
            break;
        }
    }

    if (idx < 0) {
        return 0;
    } else {
        return idx * 8 + (32 - __builtin_clz(word));
    }
}

uint32_t cc3xx_pka_set_to_power_of_two(cc3xx_pka_reg_id r0, uint32_t power)
{
    uint32_t final_word = 1 << (power % (sizeof(uint32_t) * 8));
    uint32_t word_offset = power / (8 * sizeof(uint32_t));

    cc3xx_pka_clear(CC3XX_PKA_OP_SIZE_REGISTER, r0);

    /* This isn't an operation that can use the PKA pipeline, so we need to wait
     * for the pipeline to be finished before reading the SRAM.
     */
    while(!P_CC3XX->pka.pka_done) {}

    P_CC3XX->pka.pka_sram_addr = P_CC3XX->pka.memory_map[r0] + word_offset;
    while(!P_CC3XX->pka.pka_done) {}

    P_CC3XX->pka.pka_sram_wdata = final_word;
    while(!P_CC3XX->pka.pka_done) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();

    printf("PKA executed %s: ", __func__);
    printf("[output] r%d = ");
    cc3xx_pka_read_reg(r0, pka_reg_print_buf, pka_state.reg_size);
    for (int I = 0; I < pka_state.reg_size / 4; I++) {
        printf("%08X", pka_reg_print_buf[I]);
    }
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_add(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1,
                   cc3xx_pka_reg_id res)
{
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_ADD_INC, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_add_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      int32_t imm, cc3xx_pka_reg_id res)
{
    assert(imm <= PKA_MAX_SIGNED_IMMEDIATE);
    assert(imm >= PKA_MIN_SIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_ADD_INC, size,
                                           false, r0, true, imm, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_sub(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SUB_DEC_NEG, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_sub_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      int32_t imm, cc3xx_pka_reg_id res)
{
    assert(imm <= PKA_MAX_SIGNED_IMMEDIATE);
    assert(imm >= PKA_MIN_SIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SUB_DEC_NEG, size,
                                           false, r0, true, imm, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_neg(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SUB_DEC_NEG, size,
                                           true, 0, false, r0, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_add(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r1, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODADD_MODINC, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_add_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, int32_t imm,
                          cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);

    assert(imm <= PKA_MAX_SIGNED_IMMEDIATE);
    assert(imm >= PKA_MIN_SIGNED_IMMEDIATE);

    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_greater_than_si(CC3XX_PKA_OP_SIZE_REGISTER, CC3XX_PKA_REG_N, imm));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODADD_MODINC, size,
                                           false, r0, true, imm, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_sub(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1,
                          cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r1, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODSUB_MODDEC_MODNEG,
                                           size, false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_sub_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, int32_t imm,
                          cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);

    assert(imm <= PKA_MAX_SIGNED_IMMEDIATE);
    assert(imm >= PKA_MIN_SIGNED_IMMEDIATE);

    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_greater_than_si(CC3XX_PKA_OP_SIZE_REGISTER, CC3XX_PKA_REG_N, imm));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODSUB_MODDEC_MODNEG,
                                           size, false, r0, true, imm, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_neg(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODSUB_MODDEC_MODNEG,
                                           size, true, 0, false, r0, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_and(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_and_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t mask,
                      cc3xx_pka_reg_id res)
{
    assert(mask <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, true, mask, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

bool cc3xx_pka_test_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t idx)
{
    assert((0x1 << idx) <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, true, 0x1 << idx, true, 0);


    /* We need the pipeline to finish before we read the status register for the
     * result.
     */
    while(!P_CC3XX->pka.pka_done) {}

    /* Return the inverted value of ALU_OUT_ZERO */
    return !(P_CC3XX->pka.pka_status & (0b1 << 12));
}

void cc3xx_pka_clear_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t idx,
                            cc3xx_pka_reg_id res)
{
    assert((0x1 << idx) <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, true, ~(1 << idx), false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_clear(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, true, 0, false, r0);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_or(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1,
                     cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_OR_COPY_SET0, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_or_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t mask,
                         cc3xx_pka_reg_id res)
{
    assert(mask <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_OR_COPY_SET0, size,
                                           false, r0, true, mask, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_copy(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_OR_COPY_SET0, size,
                                           false, r0, true, 0, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_set_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t idx,
                            cc3xx_pka_reg_id res)
{
    assert(idx < 32);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_AND_TST0_CLR0, size,
                                           false, r0, true, 1 << idx, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_xor(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1,
                      cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE,
                                           size, false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_xor_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t mask,
                         cc3xx_pka_reg_id res)
{
    assert(mask <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE,
                                           size, false, r0, true, mask, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_flip_bit(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, uint32_t idx,
                           cc3xx_pka_reg_id res)
{
    assert(idx < 32);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE,
                                           size, false, r0, true, 1 << idx, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

bool cc3xx_pka_are_equal(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE,
                                           size, false, r0, false, r1, true, 0);


    /* We need the pipeline to finish before we read the status register for the
     * result.
     */
    while(!P_CC3XX->pka.pka_done) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    /* Return ALU_OUT_ZERO */
    return P_CC3XX->pka.pka_status & (0b1 << 12);
}

bool cc3xx_pka_are_equal_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                            int32_t imm)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_XOR_FLIP0_INVERT_COMPARE,
                                           size, false, r0, true, imm, true, 0);


    /* We need the pipeline to finish before we read the status register for the
     * result.
     */
    while(!P_CC3XX->pka.pka_done) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    /* Return ALU_OUT_ZERO */
    return P_CC3XX->pka.pka_status & (0b1 << 12);
}

bool cc3xx_pka_less_than(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SUB_DEC_NEG, size,
                                           false, r0, false, r1, true, 0);

    /* Wait for the pipeline to be finished before reading the pka status
     * register.
     */
    while(!P_CC3XX->pka.pka_done) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    /* Return the value of ALU_SIGN_OUT */
    return P_CC3XX->pka.pka_status & (0b1 << 8);
}

bool cc3xx_pka_less_than_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, int32_t imm)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SUB_DEC_NEG, size,
                                           false, r0, true, imm, true, 0);

    /* Wait for the pipeline to be finished before reading the pka status
     * register.
     */
    while(!P_CC3XX->pka.pka_done) {}

    /* Return the value of ALU_SIGN_OUT */
    return P_CC3XX->pka.pka_status & (0b1 << 8);
}

bool cc3xx_pka_greater_than(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, cc3xx_pka_reg_id r1)
{
    return !cc3xx_pka_less_than(size, r0, r1)
        && !cc3xx_pka_are_equal(size, r0, r1);
}

bool cc3xx_pka_greater_than_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0, int32_t imm)
{
    return !cc3xx_pka_less_than_si(size, r0, imm)
        && !cc3xx_pka_are_equal_si(size, r0, imm);
}

void cc3xx_pka_shift_right_fill_0_ui(enum cc3xx_pka_op_size_t size,
                                     cc3xx_pka_reg_id r0, uint32_t shift,
                                     cc3xx_pka_reg_id res)
{
    assert(shift <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

    /* The shift operations shifts by 1 more than the number requested, so for
     * the sake of sensible semantics we decrease the shift number by 1.
     * Shifting by 0 is technically reasonable, but we can decrease code-size by
     * disallowing it via this assert.
     */
    assert(shift != 0);
    shift -= 1;

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SHR0, size,
                                           false, r0, true, shift, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_shift_right_fill_1_ui(enum cc3xx_pka_op_size_t size,
                                     cc3xx_pka_reg_id r0, uint32_t shift,
                                     cc3xx_pka_reg_id res)
{
    assert(shift <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

    /* The shift operations shifts by 1 more than the number requested, so for
     * the sake of sensible semantics we decrease the shift number by 1.
     * Shifting by 0 is technically reasonable, but we can decrease code-size by
     * disallowing it via this assert.
     */
    assert(shift != 0);
    shift -= 1;

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SHR1, size,
                                           false, r0, true, shift, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_shift_left_fill_0_ui(enum cc3xx_pka_op_size_t size,
                                    cc3xx_pka_reg_id r0, uint32_t shift,
                                    cc3xx_pka_reg_id res)
{
    assert(shift <= PKA_MAX_UNSIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

    /* The shift operations shifts by 1 more than the number requested, so for
     * the sake of sensible semantics we decrease the shift number by 1.
     * Shifting by 0 is technically reasonable, but we can decrease code-size by
     * disallowing it via this assert.
     */
    assert(shift != 0);
    shift -= 1;

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SHL0, size,
                                           false, r0, true, shift, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_shift_left_fill_1_ui(enum cc3xx_pka_op_size_t size,
                                    cc3xx_pka_reg_id r0, uint32_t shift,
                                    cc3xx_pka_reg_id res)
{
    assert(shift <= PKA_MAX_UNSIGNED_IMMEDIATE);
    assert(shift != 0);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

    shift -= 1;

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_SHL1, size,
                                           false, r0, true, shift, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mul_low_half(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                            cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MULLOW, size,
                                           false, r0, false, r1, false, res);
#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mul_high_half(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                             cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MULHIGH, size,
                                           false, r0, false, r1, false, res);
#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_div(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                   cc3xx_pka_reg_id r1, cc3xx_pka_reg_id quotient,
                   cc3xx_pka_reg_id remainder)
{
    cc3xx_pka_copy(CC3XX_PKA_OP_SIZE_REGISTER, r0, remainder);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_DIV, size,
                                           false, remainder, false, r1, false,
                                           quotient);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_mul(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r1, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODMUL, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();

    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_exp(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id r1, cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r1, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODEXP, size,
                                           false, r0, false, r1, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();

    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_mod_exp_si(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                          int32_t imm, cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));
    assert(imm <= PKA_MAX_SIGNED_IMMEDIATE);
    assert(imm >= PKA_MIN_SIGNED_IMMEDIATE);

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODEXP, size,
                                           false, r0, true, imm, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();

    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}
void cc3xx_pka_mod_inv(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                       cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_MODINV, size,
                                           true, 1, false, r0, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}

void cc3xx_pka_reduce(enum cc3xx_pka_op_size_t size, cc3xx_pka_reg_id r0,
                      cc3xx_pka_reg_id res)
{
    assert(pka_state.reg_in_use[CC3XX_PKA_REG_N]);
    assert(cc3xx_pka_less_than(CC3XX_PKA_OP_SIZE_REGISTER, r0, CC3XX_PKA_REG_N));

    /* Wait for a pipeline slot to be free before submitting this operation.
     * Note that the previous operations may still be in progress at this point.
     */
    while(!P_CC3XX->pka.pka_pipe_rdy) {}

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    printf("PKA executed %s: ", __func__);
#endif /* CC3XX_PKA_DEBUG_ENABLE */

    P_CC3XX->pka.opcode = opcode_construct(CC3XX_PKA_OPCODE_REDUCTION, size,
                                           false, r0, false, 0, false, res);

#ifdef CC3XX_PKA_DEBUG_ENABLE
    /* Conveniently, this also waits for a pipeline finish */
    pka_mem_dump();
    pka_debug_print(res);
    printf("\r\n");
#endif /* CC3XX_PKA_DEBUG_ENABLE */
}
