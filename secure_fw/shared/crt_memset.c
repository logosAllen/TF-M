/*
 * Copyright (c) 2020-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "compiler_ext_defs.h"

__naked void *memset(void *s, int c, size_t n)
{
    __asm volatile(
#ifndef __ICCARM__
        ".syntax unified                               \n"
#endif
        "   movs  r2, r2                               \n"
        "   beq   __arm_memset_exit                    \n"
        "   movs  r3, #255                             \n"
        "   ands  r1, r3                               \n"
        "   ldr   r3, =0x1010101                       \n"
        "   muls  r1, r3                               \n"
        "   mov   r12, r0                              \n"
        "   movs  r3, r0                               \n"
        "   orrs  r3, r2                               \n"
        "   movs  r0, #3                               \n"
        "   ands  r3, r0                               \n"
        "   mov   r0, r12                              \n"
        "   bne   __unaligned_arm_memset_loop          \n"
        "__aligned_arm_memset_loop:                    \n"
        "   subs  r2, #4                               \n"
        "   blt   __arm_memset_exit                    \n"
        "   str   r1, [r0, r2]                         \n"
        "   b     __aligned_arm_memset_loop            \n"
        "__unaligned_arm_memset_loop:                  \n"
        "   subs  r2, #1                               \n"
        "   blt   __arm_memset_exit                    \n"
        "   strb  r1, [r0, r2]                         \n"
        "   b __unaligned_arm_memset_loop              \n"
        "__arm_memset_exit:                            \n"
        "   bx    lr                                   \n"
    );
}
