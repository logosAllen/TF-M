
/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "backend.h"
#include "current.h"
#include "spm_ipc.h"
#include "sync.h"
#include "tfm_rpc.h"
#include "load/service_defs.h"
#include "psa/error.h"

/*
 * Send message and wake up the SP who is waiting on message queue, block the
 * current thread and triggere scheduler.
 */
static psa_status_t ipc_messaging(struct service_t *service,
                                  struct tfm_msg_body_t *msg)
{
    struct partition_t *p_owner = NULL;
    psa_signal_t signal = 0;

    if (!msg || !service || !service->p_ldinf || !service->partition) {
        tfm_core_panic();
    }

    p_owner = service->partition;
    signal = service->p_ldinf->signal;

    cs_lock();

    /* Add message to partition message list tail */
    BI_LIST_INSERT_BEFORE(&p_owner->msg_list, &msg->msg_node);

    /* Messages put. Update signals */
    p_owner->signals_asserted |= signal;

    if (p_owner->signals_waiting & signal) {
        thrd_wake_up(&p_owner->waitobj,
                     (p_owner->signals_asserted & p_owner->signals_waiting));
        p_owner->signals_waiting &= ~signal;
    }

    /*
     * If it is a NS request via RPC, it is unnecessary to block current
     * thread.
     */

    if (!is_tfm_rpc_msg(msg)) {
        thrd_wait_on(&msg->ack_evnt, p_curth);
    }

    cs_unlock();

    return PSA_SUCCESS;
}

const struct backend_inst_t backend_ipc_instance = {
    .fn_messaging = ipc_messaging,
};
