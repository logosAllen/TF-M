/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

int memcmp(const void *s1, const void *s2, size_t n)
{
    const uint8_t *p1 = (const uint8_t *)s1;
    const uint8_t *p2 = (const uint8_t *)s2;
    int result = 0;

    while (n--) {
        if ((*p1 != *p2) && (result == 0)) {
            result = *p1 - *p2;
        } else {
            p1++;
            p2++;
        }
    }

    return result;
}
