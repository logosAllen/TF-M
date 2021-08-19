/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_arch.h"

void arch_init_state_context(struct state_context_t *p_sctx, void *param,
                             uintptr_t pfn, uintptr_t pfnlr)
{
    p_sctx->r0 = (uint32_t)param;
    p_sctx->ra = (uint32_t)pfn;
    p_sctx->lr = (uint32_t)pfnlr;
    p_sctx->xpsr = XPSR_T32;
}

void arch_set_context_retcode(void *p_thrd_data, uintptr_t retcode)
{
    ARCH_SET_FULL_RETCODE(((struct thread_data_t *)p_thrd_data)->sp, retcode);
}
