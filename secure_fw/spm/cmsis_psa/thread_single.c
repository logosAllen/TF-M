/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "current.h"
#include "thread.h"
#include "tfm_arch.h"
#include "utilities.h"

/* This threading module controls one single thread only. */
static struct thread_t *p_only_thrd = NULL;

void thrd_start(struct thread_t *p_thrd,
                thrd_fn_t fn, void *param,
                uintptr_t sp_limit, uintptr_t sp)
{
    TFM_CORE_ASSERT(p_thrd != NULL || p_only_thrd == NULL);

    /* Mark it as RUNNABLE after insertion */
    thrd_set_state(p_thrd, THRD_STATE_RUNNABLE);

    tfm_arch_init_context(p_thrd->p_context_ctrl, (uintptr_t)fn, param,
                          (uintptr_t)fn&~1UL, sp_limit, sp);

    p_only_thrd = p_thrd;
}

uint32_t thrd_start_scheduler(struct thread_t **ppth)
{
    if (ppth) {
        *ppth = p_only_thrd;
    }

    return tfm_arch_refresh_hardware_context(p_only_thrd->p_context_ctrl);
}
