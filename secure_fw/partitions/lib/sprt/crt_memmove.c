/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "crt_impl_private.h"

static void *memcpy_f(void *dest, const void *src, size_t n)
{
    union tfm_mem_addr_t p_dest, p_src;

    p_dest.uint_addr = (uintptr_t)dest;
    p_src.uint_addr = (uintptr_t)src;

    /* Byte copy for unaligned address. check the last bit of address. */
    while (n && (GET_MEM_ADDR_BIT0(p_dest.uint_addr) ||
           GET_MEM_ADDR_BIT0(p_src.uint_addr))) {
        *p_dest.p_byte++ = *p_src.p_byte++;
        n--;
    }

    /* Quad byte copy for aligned address. */
    while (n >= sizeof(uint32_t)) {
        *(p_dest.p_qbyte)++ = *(p_src.p_qbyte)++;
        n -= sizeof(uint32_t);
    }

    /* Byte copy for the remaining bytes. */
    while (n--) {
        *p_dest.p_byte++ = *p_src.p_byte++;
    }

    return dest;
}

/* The assembly version 'memcpy' copies from END! */
#define memcpy_r memcpy

/*
 * For overlapped memory area:
 * 1) overlapped: use reverse memory move.
 * 2) non-overlapped: use forward memory move.
 */
void *memmove(void *dest, const void *src, size_t n)
{
    if (src >= dest) {
        return memcpy_f(dest, src, n);
    } else {
        return memcpy_r(dest, src, n);
    }
}
