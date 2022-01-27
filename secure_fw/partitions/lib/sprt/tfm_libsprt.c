/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "sprt_partition_metadata_indicator.h"
#include "tfm_libsprt.h"
#include "psa/service.h"

sp_entry_point meta_init_c(void)
{
    struct sprt_runtime_t *meta = (struct sprt_runtime_t *)PARTITION_METADATA_INDICATOR;

    return meta->thread_entry;
}

__attribute__((naked))
void sprt_main(void)
{
    __asm volatile(
#if !defined(__ICCARM__)
        ".syntax unified    \n"
#endif
        "bl meta_init_c     \n"
        "bx r0              \n"
    );
}
