/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __COMPILE_CHECK_DEFS_H__
#define __COMPILE_CHECK_DEFS_H__

#include "load/partition_static_load.h"
#include "tfm_thread.h"

#if TO_THREAD_PRIORITY(PTXN_PRI_HIGH) != THRD_PRIOR_HIGHEST
#error "Partition priority converting to thread priority error!"
#endif

#if TO_THREAD_PRIORITY(PTXN_PRI_NORMAL) != THRD_PRIOR_MEDIUM
#error "Partition priority converting to thread priority error!"
#endif

#if TO_THREAD_PRIORITY(PTXN_PRI_LOW) != THRD_PRIOR_LOWEST
#error "Partition priority converting to thread priority error!"
#endif

#endif /* __COMPILE_CHECK_DEFS_H__ */
