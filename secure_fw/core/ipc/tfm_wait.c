/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdio.h>
#include "tfm_arch_v8m.h"
#include "tfm_thread.h"
#include "tfm_utils.h"
#include "tfm_wait.h"

uint32_t tfm_condition_wait(struct tfm_condition_t *pcond, uint32_t value)
{
    TFM_ASSERT(pcond && pcond->magic == TFM_CONDITION_MAGIC);

    if (value == 0) {
        pcond->owner = tfm_thrd_curr_thread();
        tfm_thrd_set_status(pcond->owner, THRD_STAT_BLOCK);
        tfm_thrd_activate_schedule();
    }
    return value;
}

void tfm_condition_wake(struct tfm_condition_t *pcond, uint32_t value)
{
    TFM_ASSERT(pcond && pcond->magic == TFM_CONDITION_MAGIC);

    if (pcond->owner && pcond->owner->status == THRD_STAT_BLOCK) {
        tfm_thrd_set_status(pcond->owner, THRD_STAT_RUNNING);
        tfm_thrd_set_retval(pcond->owner, value);
        tfm_thrd_activate_schedule();
    }
}
