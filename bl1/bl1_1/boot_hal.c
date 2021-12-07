/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"

/* Don't erase the RAM of BL1_1, since we need it for code-sharing in bl1_2 */
__WEAK __attribute__((naked)) void boot_clear_ram_area(void)
{
    __ASM volatile(
        ".syntax unified                             \n"
        "bx      lr                                  \n"
         : : :
    );
}

