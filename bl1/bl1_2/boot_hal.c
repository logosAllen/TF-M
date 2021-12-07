/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "region_defs.h"

/* Erase both sections at the end of BL1_2 */
__WEAK __attribute__((naked)) void boot_clear_ram_area(void)
{
    __ASM volatile(
        ".syntax unified                             \n"
        "movs    r0, #0                              \n"
        "ldr     r1, =%0                             \n"
        "ldr     r2, =%1                             \n"
        "subs    r2, r2, r1                          \n"
        "Loop_1:                                     \n"
        "subs    r2, #4                              \n"
        "blt     Clear_done_1                        \n"
        "str     r0, [r1, r2]                        \n"
        "b       Loop_1                              \n"
        "Clear_done_1:                               \n"
         :
         : "X" (BL1_1_DATA_START), "X" (BL1_1_DATA_START + BL1_1_DATA_SIZE)
         : "r0" , "r1" , "r2" , "memory"
    );
    __ASM volatile(
        ".syntax unified                             \n"
        "movs    r0, #0                              \n"
        "ldr     r1, =%0                             \n"
        "ldr     r2, =%1                             \n"
        "subs    r2, r2, r1                          \n"
        "Loop_2:                                     \n"
        "subs    r2, #4                              \n"
        "blt     Clear_done_2                        \n"
        "str     r0, [r1, r2]                        \n"
        "b       Loop_2                              \n"
        "Clear_done_2:                               \n"
         :
         : "X" (BL1_2_DATA_START), "X" (BL1_2_DATA_START + BL1_2_DATA_SIZE)
         : "r0" , "r1" , "r2" , "memory"
    );
}

