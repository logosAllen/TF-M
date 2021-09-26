/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "tfm_rpc.h"
#include "tfm_spm_hal.h" /* To be checked */
#include "ffm/backend.h"
#include "load/partition_defs.h"
#include "load/service_defs.h"
#include "load/spm_load_api.h"
#include "psa/error.h"
#include "psa/service.h"

typedef psa_status_t (*service_fn_t)(psa_msg_t *msg);

/* Pointer of current thread */
struct thread_t *p_curr_thrd;

/* Declare the global component list */
struct partition_head_t partition_listhead;

/*
 * Send message and wake up the SP who is waiting on message queue, block the
 * current thread and triggere scheduler.
 */
static psa_status_t sfn_messaging(struct service_t *service,
                                  struct tfm_msg_body_t *msg)
{
    psa_status_t status;
    struct partition_t *p_curr = GET_CURRENT_COMPONENT();

    if (!msg || !service || !service->p_ldinf || !service->partition) {
        tfm_core_panic();
    }

    SET_CURRENT_COMPONENT(service->partition);
    if (!(service->partition->p_ldinf->flags & PARTITION_MODEL_IPC)
        && !(service->partition->is_initialized)
        && service->partition->p_ldinf->entry) {
        if (((thrd_fn_t)service->partition->p_ldinf->entry)(NULL)
                                                               != PSA_SUCCESS) {
            tfm_core_panic();
        }
        service->partition->is_initialized = 1;
    }
    status = ((service_fn_t)service->p_ldinf->sfn)(&msg->msg);
    SET_CURRENT_COMPONENT(p_curr);

    return tfm_spm_reply_msg(msg, status);
}

/* Parameters are treated as assuredly */
void sfn_comp_init_assuredly(struct partition_t *p_pt, uint32_t service_set)
{
    const struct partition_load_info_t *p_pldi = p_pt->p_ldinf;

    /* NS Agent is the only one to be cared. */
    if (p_pldi->flags & PARTITION_MODEL_IPC) {
        THRD_INIT(&p_pt->thrd, &p_pt->ctx_ctrl,
                  TO_THREAD_PRIORITY(PARTITION_PRIORITY(p_pldi->flags)));

        thrd_start(&p_pt->thrd,
               POSITION_TO_ENTRY(p_pldi->entry, thrd_fn_t),
               (void *)tfm_hal_get_ns_entry_point(),
               LOAD_ALLOCED_STACK_ADDR(p_pldi),
               LOAD_ALLOCED_STACK_ADDR(p_pldi) + p_pldi->stack_size);
    }

    (void)service_set;
}

/* TODO: Move SPM thread under 'partition load' management. */
#define SPM_THREAD_STACK    8192
static uint8_t spm_thread_stack[SPM_THREAD_STACK] __aligned(8);
static void *spm_thread_fn(void *p)
{
    struct partition_t *p_part, *p_curr;

    p_curr = GET_CURRENT_COMPONENT();
    /*
     * Call partition initialization routine one by one.
     * TODO: Check if partition has been initialized already.
     */
    UNI_LIST_FOR_EACH(p_part, PARTITION_LIST_ADDR) {
        if (p_part->p_ldinf->flags & PARTITION_MODEL_IPC
            || p_part->is_initialized
            || !p_part->p_ldinf->entry) {
            continue;
        }

        SET_CURRENT_COMPONENT(p_part);
        if (((thrd_fn_t)p_part->p_ldinf->entry)(NULL) != PSA_SUCCESS) {
            tfm_core_panic();
        }

        p_part->is_initialized = 1;
    }

    SET_CURRENT_COMPONENT(p_curr);

    thrd_set_state(CURRENT_THREAD, THRD_STATE_DETACH);

    tfm_arch_trigger_pendsv();
}

uint32_t sfn_system_run(void)
{
    struct thread_t *p_thrd = (struct thread_t *)spm_thread_stack;
    struct context_ctrl_t *p_ctxctrl = (struct context_ctrl_t *)(p_thrd + 1);
    uintptr_t sp_laddr = (uintptr_t)(p_ctxctrl + 1);
    uintptr_t sp_haddr = (uintptr_t)&spm_thread_stack[SPM_THREAD_STACK];

    THRD_INIT(p_thrd, p_ctxctrl, THRD_PRIOR_HIGHEST);
    thrd_start(p_thrd, spm_thread_fn, NULL, sp_laddr, sp_haddr);

    return thrd_start_scheduler(&CURRENT_THREAD);
}

const struct backend_ops_t backend_instance = {
    .comp_init_assuredly = sfn_comp_init_assuredly,
    .system_run          = sfn_system_run,
    .messaging           = sfn_messaging,
};
