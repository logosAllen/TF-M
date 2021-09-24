/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "current.h"
#include "lists.h"
#include "thread.h"
#include "load/partition_defs.h"
#include "load/spm_load_api.h"

#define SPM_THREAD_STACK_SIZE   (0x400)

uint8_t spm_thread_stack[SPM_THREAD_STACK_SIZE] __attribute__((aligned(8)));

static void spm_abi_direct(struct partition_t *p_part, thrd_fn_t fn,
                           void *param)
{
    void *pre_ctx_ctrl = p_curth->p_context_ctrl;

    p_curth->p_context_ctrl = &p_part->ctx_ctrl;
    fn(param);
    p_curth->p_context_ctrl = pre_ctx_ctrl;
}

static void spm_init_sfn(void *param)
{
    struct partition_t *p_sfn;
    struct partition_head_t *head = (struct partition_head_t *)param;

    if (!head) {
        tfm_core_panic();
    }

    UNI_LIST_FOR_EACH(p_sfn, head) {
        if (p_sfn->p_ldinf->entry) {
            spm_abi_direct(p_sfn,
                           POSITION_TO_ENTRY(p_sfn->p_ldinf->entry, thrd_fn_t),
                           param);
        }
    }

    thrd_set_state(p_curth, THRD_STATE_DETACH);

    (void)tfm_arch_trigger_pendsv();
}

void spm_thread_init(struct partition_head_t *head)
{
    struct partition_t *partition;

    if (head->next == NULL) {
        return;
    }

    /* The spm thread must be the first to run. */
    if (p_curth) {
        tfm_core_panic();
    }

    partition = (struct partition_t *)&spm_thread_stack[SPM_THREAD_STACK_SIZE];
    partition--;

    p_curth = &partition->thrd;
    THRD_SYNC_INIT(&partition->waitobj);
    THRD_INIT(&partition->thrd, &partition->ctx_ctrl,
              TO_THREAD_PRIORITY(PARTITION_PRI_HIGHEST));
    partition->p_boundaries = (void *)1;
    thrd_start(&partition->thrd,
               POSITION_TO_ENTRY(spm_init_sfn, thrd_fn_t),
               (void *)head,
               (uintptr_t)spm_thread_stack,
               (uintptr_t)partition & (~0x7));
}
