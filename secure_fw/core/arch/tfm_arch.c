/*
 * Copyright (c) 2018-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_arch.h"
#include "tfm_core_utils.h"
#include "core/tfm_core_svc.h"

/* Macros to pick linker symbols and allow to form the partition data base */
#define REGION(a, b, c) a##b##c
#define REGION_NAME(a, b, c) REGION(a, b, c)
#define REGION_DECLARE(a, b, c) extern uint32_t REGION_NAME(a, b, c)

REGION_DECLARE(Image$$, ARM_LIB_STACK, $$ZI$$Base);
REGION_DECLARE(Image$$, ARM_LIB_STACK_MSP, $$ZI$$Base);

#ifdef TFM_PSA_API
static void tfm_arch_init_state_ctx(struct tfm_state_context_t *p_stat_ctx,
                                    void *param, uintptr_t pfn)
{
    p_stat_ctx->r0 = (uint32_t)param;
    p_stat_ctx->ra = (uint32_t)pfn;
    /*
     * Prevent thread exits:
     * Only T32 is supported, so bit[0] must be 1. Clear the bit[0] of LR to
     * trigger a fault.
     */
    p_stat_ctx->lr = ((uint32_t)pfn) & (~1UL);
    p_stat_ctx->xpsr = XPSR_T32;
}

void tfm_arch_init_context(struct tfm_arch_ctx_t *p_actx,
                           void *param, uintptr_t pfn,
                           uintptr_t stk_btm, uintptr_t stk_top)
{
    /*
     * For security consideration, set unused registers into ZERO;
     * and only necessary registers are set here.
     */
    struct tfm_state_context_t *p_stat_ctx =
                            (struct tfm_state_context_t *)stk_top;

    /*
     * Shift back SP to leave space for holding base context
     * since thread is kicked off through exception return.
     */
    p_stat_ctx--;

    /* State context is considerate at thread start.*/
    tfm_core_util_memset(p_stat_ctx, 0, sizeof(*p_stat_ctx));
    tfm_arch_init_state_ctx(p_stat_ctx, param, pfn);

    /* Initialize architecture context */
    tfm_core_util_memset(p_actx, 0, sizeof(*p_actx));
    tfm_arch_init_actx(p_actx, (uint32_t)p_stat_ctx, (uint32_t)stk_btm);
}

#endif /* TFM_PSA_API */

void tfm_arch_init(void)
{
    /* Set Stack Pointer limit */
    tfm_arch_set_psplim((uint32_t)&REGION_NAME(Image$$, ARM_LIB_STACK,
                                               $$ZI$$Base));
    tfm_arch_set_msplim((uint32_t)&REGION_NAME(Image$$, ARM_LIB_STACK_MSP,
                                               $$ZI$$Base));
    /* Enables fault handlers */
    tfm_arch_enable_fault_handlers();

    tfm_arch_prioritize_secure_exception();
    tfm_arch_set_pendsv_priority();
}

__attribute__((naked, noinline))
uint32_t tfm_arch_privileged_execution(uint32_t fn)
{
    __ASM volatile("SVC %0         \n"
                   "BX LR          \n"
                   : : "I" (TFM_SVC_PRIVILEGED_EXE));
}
