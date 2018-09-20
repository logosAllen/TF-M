/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdio.h>
#include "utils.h"

void *memset_m(void *dst, uint8_t c, size_t size)
{
    uint8_t *dst_unaligned = (uint8_t *)dst;
    uint32_t *dst_aligned;
    uint32_t full_pattern;

    while (((uint32_t)dst_unaligned & 0x3) && size--) {
        *dst_unaligned++ = c;
    }

    full_pattern = (c << 24) | (c << 16) | (c << 8) | c;
    dst_aligned = (uint32_t *)dst_unaligned;

    while (size >= sizeof(uint32_t)) {
        *dst_aligned++ = full_pattern;
        size -= sizeof(uint32_t);
    }

    dst_unaligned = (uint8_t *)dst_aligned;
    while(size--) {
        *dst_unaligned++ = c;
    }

    return dst;
}

void *memcpy_m(void *dst, const void *src, size_t size)
{
    uint8_t *dst_unaligned = (uint8_t *)dst;
    uint8_t *src_unaligned = (uint8_t *)src;
    uint32_t *dst_aligned, *src_aligned;

    while (((uint32_t)dst_unaligned & 0x3) &&
           ((uint32_t)src_unaligned & 0x3) && size--) {
        *dst_unaligned++ = *src_unaligned++;
    }

    dst_aligned = (uint32_t *)dst_unaligned;
    src_aligned = (uint32_t *)src_unaligned;

    while (size >= sizeof(uint32_t)) {
        *dst_aligned++ = *src_aligned++;
        size -= sizeof(uint32_t);
    }

    dst_unaligned = (uint8_t *)dst_aligned;
    src_unaligned = (uint8_t *)src_aligned;

    while (size--) {
        *dst_unaligned++ = *src_unaligned++;
    }

    return dst;
}

void panic(void)
{
    while(1);
}

