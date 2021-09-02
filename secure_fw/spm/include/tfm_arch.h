/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_ARCH_H__
#define __TFM_ARCH_H__

/* This header file collects the architecture related operations. */

#include <stddef.h>
#include <inttypes.h>
#include "tfm_hal_device_header.h"
#include "cmsis_compiler.h"

#if defined(__ARM_ARCH_8_1M_MAIN__) || \
    defined(__ARM_ARCH_8M_MAIN__)  || defined(__ARM_ARCH_8M_BASE__)
#include "tfm_arch_v8m.h"
#elif defined(__ARM_ARCH_6M__) || defined(__ARM_ARCH_7M__) || \
      defined(__ARM_ARCH_7EM__)
#include "tfm_arch_v6m_v7m.h"
#else
#error "Unsupported ARM Architecture."
#endif

#define XPSR_T32            0x01000000

/* State context defined by architecture */
struct tfm_state_context_t {
    uint32_t    r0;
    uint32_t    r1;
    uint32_t    r2;
    uint32_t    r3;
    uint32_t    r12;
    uint32_t    lr;
    uint32_t    ra;
    uint32_t    xpsr;
};

/* Full thread context for 'scheduler' usage. */
struct full_context_t {
    uint32_t                    callee[8];     /* R4-R11. NOT ORDERED!!    */
    struct tfm_state_context_t  stat_ctx;      /* State context.           */
};

/* Context control */
struct context_ctrl_t {
    uint32_t                sp;        /* Stack pointer (higher address)   */
    uint32_t                sp_limit;  /* Stack limit (lower address)      */
    uint32_t                reserved;  /* Reserved value.                  */
    uint32_t                exc_ret;   /* EXC_RETURN pattern.              */
};

/*
 * The context on MSP when de-privileged FLIH Function calls SVC to return.
 * It is the same when de-privileged FLIH Function is ready to run.
 */
struct context_flih_ret_t {
    uint64_t stack_seal;
    uint32_t callee[8]; /* R4-R11 */
    uint32_t exc_ret;   /* EXC_RETURN value when interrupt exception ocurrs */
    uint32_t psp;       /* PSP when interrupt exception ocurrs */
    struct tfm_state_context_t state_ctx; /* ctx on SVC_PREPARE_DEPRIV_FLIH */
};

/* Offset to the state context inside a thread context. */
#define ARCH_CTX_FULL_TO_STATE_OFFSET offsetof(struct full_context_t, statctx)

#define ARCH_SET_FULL_RETCODE(pfctx, retcode) do {                        \
                ((struct full_context_t *)(pfctx))->statctx.r0 = retcode; \
            } while (0)

/**
 * \brief Get Link Register
 * \details Returns the value of the Link Register (LR)
 * \return LR value
 */
#if !defined ( __ICCARM__ )
__attribute__ ((always_inline)) __STATIC_INLINE uint32_t __get_LR(void)
{
    register uint32_t result;

    __ASM volatile ("MOV %0, LR\n" : "=r" (result));
    return result;
}
#endif

__attribute__ ((always_inline))
__STATIC_INLINE uint32_t __get_active_exc_num(void)
{
    IPSR_Type IPSR;

    /* if non-zero, exception is active. NOT banked S/NS */
    IPSR.w = __get_IPSR();
    return IPSR.b.ISR;
}

__attribute__ ((always_inline))
__STATIC_INLINE void __set_CONTROL_SPSEL(uint32_t SPSEL)
{
    CONTROL_Type ctrl;

    ctrl.w = __get_CONTROL();
    ctrl.b.SPSEL = SPSEL;
    __set_CONTROL(ctrl.w);
    __ISB();
}

/* Trigger pendSV */
uint32_t tfm_arch_trigger_pendsv(void);

/* Set secure exceptions priority. */
void tfm_arch_set_secure_exception_priorities(void);

/* Configure various extensions. */
void tfm_arch_config_extensions(void);

/* Clear float point status. */
void tfm_arch_clear_fp_status(void);

/*
 * This function is called after SPM has initialized.
 * It frees the stack used by SPM initialization and do Exception Return.
 * It does not return.
 */
void tfm_arch_free_msp_and_exc_ret(uint32_t exc_return);

void tfm_arch_set_context_ret_code(void *p_ctx_ctrl, uintptr_t ret_code);

void tfm_arch_init_state_context(struct tfm_state_context_t *p_sctx,
                                 void *param,
                                 uintptr_t pfn, uintptr_t pfnlr);

/* Init a thread context on thread stack and update the thread data. */
void tfm_arch_init_context(void *p_ctx_ctrl,
                           uintptr_t pfn, void *param, uintptr_t pfnlr,
                           uintptr_t sp_limit, uintptr_t sp);

/* The p_ctx_ctrl must have been initialized by tfm_arch_init_context */
uint32_t tfm_arch_refresh_hardware_context(void *p_ctx_ctrl);

void arch_lock_scheduler(void);
void arch_unlock_scheduler(void);

#endif
