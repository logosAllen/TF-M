/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "current.h"
#include "spm_sfn.h"
#include "tfm_rpc.h"
#include "tfm_spm_hal.h" /* To be checked */
#include "ffm/backend.h"
#include "load/partition_defs.h"
#include "load/service_defs.h"
#include "load/spm_load_api.h"
#include "psa/error.h"

typedef psa_status_t (*service_fn_t)(struct msg_t *msg);

/* Default backend declares model-specific globals. */
#if BACKEND_DEFAULT == BACKEND_SFN

/* Pointer of current thread */
struct thread_t *p_curr_thrd;

/* Declare the global component list */
struct partition_head_t partitions_listhead;

#endif

/*
 * Send message and wake up the SP who is waiting on message queue, block the
 * current thread and triggere scheduler.
 */
static psa_status_t sfn_messaging(struct service_t *service,
                                  struct tfm_msg_body_t *msg)
{
    psa_status_t status;
    struct partition_t *p_curr = GET_CURRENT_COMPONENT;

    if (!msg || !service || !service->p_ldinf || !service->partition) {
        tfm_core_panic();
    }

    SET_CURRENT_COMPONENT(service->partition);
    status = ((service_fn_t)service->p_ldinf->sfn)(&msg->msg);
    SET_CURRENT_COMPONENT(p_curr);

    return status;
}

/* Parameters are treated as assuredly */
void sfn_comp_init_assuredly(struct partition_t *p_pt, uint32_t service_set)
{
    /* NS Agent is the only one to be cared. */
    if (p_pldi->pid == TFM_SP_NON_SECURE_ID) {
        const struct partition_load_info_t *p_pldi = p_pt->p_ldinf;
        void *p_param = NULL;

        THRD_INIT(&p_pt->thrd, &p_pt->ctx_ctrl,
            TO_THREAD_PRIORITY(PARTITION_PRIORITY(p_pldi->flags)));

        p_param = (void *)tfm_spm_hal_get_ns_entry_point();

        thrd_start(&p_pt->thrd,
               POSITION_TO_ENTRY(p_pldi->entry, thrd_fn_t), p_param,
               LOAD_ALLOCED_STACK_ADDR(p_pldi),
               LOAD_ALLOCED_STACK_ADDR(p_pldi) + p_pldi->stack_size);
    }

    (void)service_set;
}

uint32_t sfn_system_run(void)
{
    struct partition_t *p_part;
    /*
     * Call partition initialization routine one by one.
     * TODO: Check if partition has been initialized already.
     */
    UNI_LIST_FOR_EACH(p_part, &PARTITION_LIST) {
        SET_CURRENT_COMPONENT(p_part);
        ((thrd_fn_t)p_part->p_ldinf->entry)(NULL);
    }

    SET_CURRENT_COMPONENT(GET_THRD_OWNER(CURRENT_THREAD));

    return thrd_start_scheduler(&CURRENT_THREAD);
}

const struct backend_instance_t backend_sfn = {
    .comp_init_assuredly = sfn_comp_init_assuredly,
    .system_run          = sfn_system_run,
    .messaging           = sfn_messaging,
};
