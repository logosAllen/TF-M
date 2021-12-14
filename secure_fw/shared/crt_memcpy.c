/*
 * Copyright (c) 2019-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "compiler_ext_defs.h"

__naked void *memcpy(void *dest, const void *src, size_t n)
{
    __asm volatile(
#ifndef __ICCARM__
        ".syntax unified                               \n"
#endif
        "   movs  r2, r2                               \n"
        "   beq   __arm_memcpy_exit                    \n"
        "   movs  r3, r0                               \n"
        "   orrs  r3, r1                               \n"
        "   orrs  r3, r2                               \n"
        "   mov   r12, r0                              \n"
        "   movs  r0, #3                               \n"
        "   ands  r3, r0                               \n"
        "   mov   r0, r12                              \n"
        "   bne   __unaligned_arm_memcpy_loop          \n"
        "__aligned_arm_memcpy_loop:                    \n"
        "   subs  r2, #4                               \n"
        "   blt   __arm_memcpy_exit                    \n"
        "   ldr   r3, [r1, r2]                         \n"
        "   str   r3, [r0, r2]                         \n"
        "   b     __aligned_arm_memcpy_loop            \n"
        "__unaligned_arm_memcpy_loop:                  \n"
        "   subs  r2, #1                               \n"
        "   blt   __arm_memcpy_exit                    \n"
        "   ldrb  r3, [r1, r2]                         \n"
        "   strb  r3, [r0, r2]                         \n"
        "   b __unaligned_arm_memcpy_loop              \n"
        "__arm_memcpy_exit:                            \n"
        "   bx    lr                                   \n"
    );
}
