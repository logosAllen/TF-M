/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_ARCH_H__
#define __TFM_ARCH_H__

/* This header file collects the architecture related operations. */

#include <inttypes.h>
#include "cmsis.h"
#include "cmsis_compiler.h"

#if defined(__ARM_ARCH_8M_MAIN__) || defined(__ARM_ARCH_8M_BASE__)
#include "tfm_arch_v8m.h"
#else
#error "Unsupported ARM Architecture."
#endif

#define XPSR_T32            0x01000000

/* General core state context */
struct tfm_state_context_base {
    uint32_t    r0;
    uint32_t    r1;
    uint32_t    r2;
    uint32_t    r3;
    uint32_t    r12;
    uint32_t    ra_lr;
    uint32_t    ra;
    uint32_t    xpsr;
};

/* Architecture specific thread context extension */
struct tfm_state_context_ext;

#define TFM_STATE_1ST_ARG(ctx)     \
                    (((struct tfm_state_context_base *)(ctx)->ctxb.sp)->r0)
#define TFM_STATE_2ND_ARG(ctx)     \
                    (((struct tfm_state_context_base *)(ctx)->ctxb.sp)->r1)
#define TFM_STATE_3RD_ARG(ctx)     \
                    (((struct tfm_state_context_base *)(ctx)->ctxb.sp)->r2)
#define TFM_STATE_4TH_ARG(ctx)     \
                    (((struct tfm_state_context_base *)(ctx)->ctxb.sp)->r3)
#define TFM_STATE_RET_VAL(ctx)     \
                    (((struct tfm_state_context_base *)(ctx)->ctxb.sp)->r0)

/* Disable NS exceptions by setting NS PRIMASK to 1 */
#define TFM_NS_EXC_DISABLE()    __TZ_set_PRIMASK_NS(1)
/* Enable NS exceptions by setting NS PRIMASK to 0 */
#define TFM_NS_EXC_ENABLE()     __TZ_set_PRIMASK_NS(0)

__STATIC_INLINE void tfm_trigger_pendsv(void)
{
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

/*
 * Initialize CPU architecture specific thread context extension
 */
void tfm_core_arch_initialize_ctx_ext(struct tfm_state_context_ext *p_ctxb,
                                      uint32_t sp, uint32_t sp_limit);


/*
 * Set CPU architecture specific AIRCR register
 */
void tfm_core_arch_set_aircr(void);

#endif
