/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_THREAD_FN_CALLS_H__
#define __TFM_THREAD_FN_CALLS_H__

#include <stdint.h>
#include "psa/service.h"

/*
 * Executes with interrupt unmasked.Check the necessity of switching to SPM
 * stack and lock scheduler. Return value is the pair of SPM SP and PSPLIM if
 * necessary. Otherwise, zeros.
 */
uint64_t thread_fn_call_entering(void);

/*
 * Executes with interrupt masked.
 * Check return value from backend and trigger scheduler in PendSV if necessary.
 */
psa_status_t thread_fn_call_exiting(psa_status_t status);

#endif /* __TFM_THREAD_FN_CALLS_H__ */
