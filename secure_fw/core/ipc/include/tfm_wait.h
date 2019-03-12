/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_WAIT_H__
#define __TFM_WAIT_H__

#include "cmsis_compiler.h"

#define TFM_CONDITION_MAGIC               0x636f6e64

struct tfm_condition_t {
    uint32_t magic;               /* 'cond'              */
    struct tfm_thrd_ctx *owner;   /* Waiting thread      */
};

/*
 * Initialize a condition object.
 *
 * Parameters:
 *  pcond      -    The pointer of condition object allocated by the caller
 */
void __STATIC_INLINE tfm_condition_init(struct tfm_condition_t *pcond)
{
    pcond->magic = TFM_CONDITION_MAGIC;
    pcond->owner = NULL;
}

/*
 * Wait on an condition object.
 *
 * Parameters:
 *  pcond      -    The pointer of condition object allocated by the caller
 *  value      -    Value to be estimated
 *
 * Return:
 *  Return parameter 'value' if it is not ZERO, or blocks caller thread.
 */
uint32_t tfm_condition_wait(struct tfm_condition_t *pcond, uint32_t value);

/*
 * Wake up an condition object.
 *
 * Parameters :
 *  pcond      -    The pointer of condition object allocated by the caller
 *  value      -    Value to be estimated
 *
 * Notes :
 *  Wake up the blocked thread and set parameter 'value' as the return value.
 */
void tfm_condition_wake(struct tfm_condition_t *pcond, uint32_t value);

#endif
