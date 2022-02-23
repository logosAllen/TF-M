/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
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
        "   movs  r3, #0xff                            \n"
        "   ands  r1, r3                               \n"
        "   ldr   r3, =0x1010101                       \n"
        "   muls  r1, r3                               \n"
        "   mov   r12, r0                              \n"
        "   movs  r3, r0                               \n"
        "   orrs  r3, r2                               \n"
        "   movs  r0, #3                               \n"
        "   ands  r3, r0                               \n"
        "   mov   r0, r12                              \n"
        "   bne   tfm_memset_unaligned_set_loop        \n"
        "tfm_memset_aligned_set_loop:                  \n"
        "   subs  r2, #4                               \n"
        "   blt   tfm_memset_set_exit                  \n"
        "   str   r1, [r0, r2]                         \n"
        "   b     tfm_memset_aligned_set_loop          \n"
        "tfm_memset_unaligned_set_loop:                \n"
        "   subs  r2, #1                               \n"
        "   blt   tfm_memset_set_exit                  \n"
        "   strb  r1, [r0, r2]                         \n"
        "   b tfm_memset_unaligned_set_loop            \n"
        "tfm_memset_set_exit:                          \n"
        "   bx    lr                                   \n"
    );
}
