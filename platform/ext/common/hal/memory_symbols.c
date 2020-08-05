/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "region.h"

REGION_DECLARE(Image$$, TFM_UNPRIV_DATA, $$RW$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_DATA, $$RW$$Limit);

uintptr_t hal_mem_pmetaind_start =
                (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_DATA, $$RW$$Base);
uintptr_t hal_mem_pmetaind_end =
                (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_DATA, $$RW$$Limit);
