/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <stddef.h>
#include "tfm_libsprt_c.h"

/*
 * Since memcpy() already covers memmove(), so just implement memmove
 * and invoke memmove in memcpy function.
 */

void *tfm_sprt_c_memcpy(void *dest, const void *src, size_t n)
{
    return tfm_sprt_c_memmove(dest, src, n);
}
