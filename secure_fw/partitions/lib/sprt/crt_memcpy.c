/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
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
        "   movs  r3, r0                               \n"
        "   orrs  r3, r1                               \n"
        "   orrs  r3, r2                               \n"
        "   adds  r2, r1                               \n"
        "   mov   r12, r0                              \n"
        "   movs  r0, #3                               \n"
        "   ands  r3, r0                               \n"
        "   mov   r0, r12                              \n"
        "   bne   tfm_memcpy_unaligned_copy_loop       \n"
        "tfm_memcpy_aligned_copy_loop:                 \n"
        "   cmp   r1, r2                               \n"
        "   bge   tfm_memcpy_copy_exit                 \n"
        "   ldr   r3, [r1]                             \n"
        "   str   r3, [r0]                             \n"
        "   adds  r1, #4                               \n"
        "   adds  r0, #4                               \n"
        "   b     tfm_memcpy_aligned_copy_loop         \n"
        "tfm_memcpy_unaligned_copy_loop:               \n"
        "   cmp   r1, r2                               \n"
        "   bge   tfm_memcpy_copy_exit                 \n"
        "   ldrb  r3, [r1]                             \n"
        "   strb  r3, [r0]                             \n"
        "   adds  r1, #1                               \n"
        "   adds  r0, #1                               \n"
        "   b tfm_memcpy_unaligned_copy_loop           \n"
        "tfm_memcpy_copy_exit:                         \n"
        "   bx    lr                                   \n"
    );
}
