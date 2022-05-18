/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BUILD_CONFIG_CHECK__
#define __BUILD_CONFIG_CHECK__

/*
 * This file checks whether the build configurations is set correctly or not.
 * Also sets necessary toolchain-specific configurations.
 */

/*
 * The default semihosting underlying triggers exceptions (Usually by a 'BKPT'
 * instruction) to request semihosting handling, while a firmware does not
 * provided corresponded handler for this instruction.
 *
 * Besides semihosting, a few extrat symbols need to be re-targetted if 'main'
 * has 'argv'. The following symbol can prevent both semihosting underlying
 * and 'argv' usage for 'main'. (Armclang takes 'main' as default application
 * entry).
 */
#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
__asm("  .global __ARM_use_no_argv\n");
#endif

/* Check isolation levels. */
#ifndef TFM_LVL
#error TFM_LVL is not defined!
#elif (TFM_LVL != 1) && (TFM_LVL != 2) && (TFM_LVL != 3)
#error Invalid TFM_LVL value. Only TFM_LVL 1, 2 and 3 are supported in IPC model!
#endif

/* Check if there are unsupported thread priority. */
#include "load/spm_load_api.h"
#include "thread.h"

#if TO_THREAD_PRIORITY(PARTITION_PRI_HIGHEST) != THRD_PRIOR_HIGHEST ||  \
    TO_THREAD_PRIORITY(PARTITION_PRI_HIGH) != THRD_PRIOR_HIGH ||        \
    TO_THREAD_PRIORITY(PARTITION_PRI_NORMAL) != THRD_PRIOR_MEDIUM ||    \
    TO_THREAD_PRIORITY(PARTITION_PRI_LOW) != THRD_PRIOR_LOW ||          \
    TO_THREAD_PRIORITY(PARTITION_PRI_LOWEST) != THRD_PRIOR_LOWEST
#error "Partition priority converting to thread priority error!"
#endif

#endif /* __BUILD_CONFIG_CHECK__ */
