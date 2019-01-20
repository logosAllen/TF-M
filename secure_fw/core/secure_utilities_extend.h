/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SECURE_UTILITIES_EXTEND_H__
#define __SECURE_UTILITIES_EXTEND_H__

#include "string.h"
#include <stdint.h>

__attribute__ ((always_inline)) static inline
void tfm_memcpy(void *dest, const void *src, uint32_t size)
{
    memcpy(dest, src, size);
}

__attribute__ ((always_inline)) static inline
int32_t tfm_memcmp(const void * ptr1, const void * ptr2, size_t num)
{
    return (memcmp(ptr1, ptr2, num));
}

__attribute__ ((always_inline)) static inline
void * tfm_memset(void * ptr, int value, size_t num)
{
    return (memset(ptr, value, num));
}

#endif /* __SECURE_UTILITIES_H__ */
