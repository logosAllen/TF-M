/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "region.h"

REGION_DECLARE(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Base);
REGION_DECLARE(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Limit);

uintptr_t hal_mem_spmeta_start =
    (uintptr_t)&REGION_NAME(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Base);
uintptr_t hal_mem_spmeta_end =
    (uintptr_t)&REGION_NAME(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Limit);
