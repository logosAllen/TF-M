/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <stddef.h>
#include "tfm_libsprt_c.h"

union tfm_addr_type_t {
    uintptr_t uint_addr;
    uint8_t *p_byte;
    uint16_t *p_word;
    uint32_t *p_dword;
};

/*
 * Consider 3 conditions.
 * 1) double word copy
 * 2) word copy
 * 3) byte copy
 *
 * And for overlapped memory area.
 * 1) overlapped: use backward memory move.
 * 2) non-overlapped: use forward memory move.
 */

static void *tfm_memmove_forward(void *dest, const void *src, size_t n)
{
    union tfm_addr_type_t p_dest, p_src;

    p_dest.uint_addr = (uintptr_t)dest;
    p_src.uint_addr = (uintptr_t)src;

    /* byte copy for unaligned address. check the last bit of address. */
    while (n && ((p_dest.uint_addr & 0x1) || (p_src.uint_addr & 0x1))) {
        *p_dest.p_byte++ = *p_src.p_byte++;
        n--;
    }

    /* word copy for word-aligned address. check the 2nd last bit of address. */
    while (n >= sizeof(uint16_t) && ((p_dest.uint_addr & 0x2) ||
                                     (p_src.uint_addr & 0x2))) {
        *(p_dest.p_word)++ = *(p_src.p_word)++;
        n -= sizeof(uint16_t);
    }

    /* double word copy for double-word-aligned address. */
    while (n >= sizeof(uint32_t)) {
        *(p_dest.p_dword)++ = *(p_src.p_dword)++;
        n -= sizeof(uint32_t);
    }

    /* byte copy for the remaning bytes. */
    while (n--) {
        *p_dest.p_byte++ = *p_src.p_byte++;
    }

    return dest;
}

static void *tfm_memmove_backward(void *dest, const void *src, size_t n)
{
    union tfm_addr_type_t p_dest, p_src;

    p_dest.uint_addr = (uintptr_t)dest + n;
    p_src.uint_addr = (uintptr_t)src + n;

    /* byte copy for unaligned address. check the last bit of address. */
    while (n && ((p_dest.uint_addr & 0x1) || (p_src.uint_addr & 0x1))) {
        *(--p_dest.p_byte) = *(--p_src.p_byte);
        n--;
    }

    /* word copy for word-aligned address. check the 2nd last bit of address. */
    while (n >= sizeof(uint16_t) && ((p_dest.uint_addr & 0x2) ||
                                     (p_src.uint_addr & 0x2))) {
        *(--p_dest.p_word) = *(--p_src.p_word);
        n -= sizeof(uint16_t);
    }

    /* double word copy for double-word-aligned address. */
    while (n >= sizeof(uint32_t)) {
        *(--p_dest.p_dword) = *(--p_src.p_dword);
        n -= sizeof(uint32_t);
    }

    /* byte copy for the remaning bytes. */
    while (n--) {
        *(--p_dest.p_byte) = *(--p_src.p_byte);
    }

    return dest;
}

void *tfm_sprt_c_memmove(void *dest, const void *src, size_t n)
{
    /*
     * FixMe: Add a "assert (dest == NULL || src == NULL)" here
     * after "assert()" for sprtl is implemented.
     */
    if (src < dest) {
        tfm_memmove_backward(dest, src, n);
    } else {
        tfm_memmove_forward(dest, src, n);
    }

    return dest;
}
