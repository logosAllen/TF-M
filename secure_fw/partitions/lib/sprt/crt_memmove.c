/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "compiler_ext_defs.h"

__naked static void *memcpy_r(void *dest, const void *src, size_t n)
{
    __asm volatile(
#ifndef __ICCARM__
        ".syntax unified                               \n"
#endif
        "   movs  r3, r0                               \n"
        "   orrs  r3, r1                               \n"
        "   orrs  r3, r2                               \n"
        "   mov   r12, r0                              \n"
        "   movs  r0, #3                               \n"
        "   ands  r3, r0                               \n"
        "   mov   r0, r12                              \n"
        "   bne   tfm_memcpy_r_unaligned_copy_loop     \n"
        "tfm_memcpy_r_aligned_copy_loop:               \n"
        "   subs  r2, #4                               \n"
        "   blt   tfm_memcpy_r_copy_exit               \n"
        "   ldr   r3, [r1, r2]                         \n"
        "   str   r3, [r0, r2]                         \n"
        "   b     tfm_memcpy_r_aligned_copy_loop       \n"
        "tfm_memcpy_r_unaligned_copy_loop:             \n"
        "   subs  r2, #1                               \n"
        "   blt   tfm_memcpy_r_copy_exit               \n"
        "   ldrb  r3, [r1, r2]                         \n"
        "   strb  r3, [r0, r2]                         \n"
        "   b tfm_memcpy_r_unaligned_copy_loop         \n"
        "tfm_memcpy_r_copy_exit:                       \n"
        "   bx    lr                                   \n"
    );
}

/*
 * For overlapped memory area:
 * 1) overlapped: use reverse memory move.
 * 2) non-overlapped: use forward memory move.
 */
void *memmove(void *dest, const void *src, size_t n)
{
    /*
     * FixMe: Add a "assert (dest == NULL || src == NULL)" here
     * after "assert()" for sprtl is implemented.
     */
    if (src >= dest) {
        memcpy(dest, src, n);
    } else {
        memcpy_r(dest, src, n);
    }

    return dest;
}
