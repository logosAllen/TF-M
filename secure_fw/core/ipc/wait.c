/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdio.h>
#include "pe_v8m.h"
#include "thread.h"
#include "utils.h"
#include "wait.h"

void event_wait(struct event_ctx *pevt)
{
    struct thrd_ctx *curr_thrd = thrd_curr_thread();

    ASSERT(pevt && pevt->magic == EVENT_MAGIC);

    if (pevt->status == EVENT_STAT_WAITED) {
        pevt->owner = curr_thrd;
        pevt->retval = _PE_1ST_ARG(&pevt->owner->pe_ctx);
        thrd_set_status(pevt->owner, THRD_STAT_BLOCK);
        thrd_activate_schedule();
    }

    pevt->status = EVENT_STAT_WAITED;
}

/* Just peek the status to see if caller would block. */
uint32_t event_peek(struct event_ctx *pevt)
{
    ASSERT(pevt && pevt->magic == EVENT_MAGIC);

    return pevt->status;
}

void event_signal(struct event_ctx *pevt)
{
    ASSERT(pevt && pevt->magic == EVENT_MAGIC);

    pevt->status = EVENT_STAT_SIGNALED;

    /*
     * Just wake the blocked owner up and keep status as EVENT_STAT_WAITED
     * if there is an owner. Or the second mutex_wait caller will return
     * without block since status is EVENT_STAT_SIGNALED.
     */
    if (pevt->owner && pevt->owner->status == THRD_STAT_BLOCK) {
        thrd_set_status(pevt->owner, THRD_STAT_RUNNING);
        thrd_set_retval(pevt->owner, pevt->retval);
        thrd_activate_schedule();
    }
}

void event_owner_retval(struct event_ctx *pmtx, uint32_t retval)
{
    ASSERT(pmtx && pmtx->magic == EVENT_MAGIC);

    pmtx->retval = retval;
}

