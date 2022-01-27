/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "compiler_ext_defs.h"
#include "sprt_partition_metadata_indicator.h"
#include "sprt_main.h"
#include "psa/service.h"

#if defined(__ICCARM__)
#pragma required = meta_init_c
#endif

/* Note: add parameter when involving heap */
__used static uintptr_t meta_init_c(void *p)
{
    return (uintptr_t)(THIS_METADATA_PTR()->fn_entry);
}

__naked void sprt_main(void *p)
{
    __asm volatile(
#if !defined(__ICCARM__)
        ".syntax unified    \n"
#endif
        "bl meta_init_c     \n"
        "bx r0              \n"
    );
}
