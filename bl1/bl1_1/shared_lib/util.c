/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "util.h"

#include "fih.h"
#include <string.h>

#ifdef TFM_FIH_PROFILE_ON
fih_int bl_fih_memeql(const void *ptr1, const void *ptr2, size_t num)
{
    fih_int is_equal = FIH_FAILURE;
    size_t idx;

    for (idx = 0; idx < num; idx++) {
        if (((uint8_t *)ptr1)[idx] != ((uint8_t *)ptr2)[idx]) {
            FIH_RET(FIH_FAILURE);
        }

        fih_delay();

        if (((uint8_t *)ptr1)[idx] != ((uint8_t *)ptr2)[idx]) {
            FIH_RET(FIH_FAILURE);
        }
    }

    if (idx != num) {
        FIH_RET(FIH_FAILURE);
    } else {
        is_equal = FIH_SUCCESS;
    }

    FIH_RET(is_equal);
}
#else
fih_int bl_fih_memeql(const void *ptr1, const void *ptr2, size_t num)
{
    return memcmp(ptr1, ptr2, num);
}
#endif /* TFM_FIH_PROFILE_ON */
