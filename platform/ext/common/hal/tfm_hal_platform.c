/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "region.h"
#include "tfm_spm_hal.h"
#include "tfm_hal_platform.h"
#include "log/tfm_assert.h"

REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit);
REGION_DECLARE(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Base);
REGION_DECLARE(Image$$, PARTITION_METADATA_INDICATOR, $$RW$$Limit);

tfm_hal_status_t tfm_hal_get_meminfo(enum tfm_hal_meminfo_t type,
                                     uintptr_t *base, size_t *len)
{
    if (base == NULL || len == NULL) {
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    switch (type) {
    case TFM_HAL_MEMINFO_NS_ENTRY_AREA:
        *base = (uintptr_t)tfm_spm_hal_get_ns_entry_point();
        *len = sizeof(*base);
        break;
    case TFM_HAL_MEMINFO_NS_LAUNCH_ADDR:
        *base = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
        *len = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit) -
               (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
        break;
    case TFM_HAL_MEMINFO_PARTITION_META_POINTER:
        *base = (uintptr_t)&REGION_NAME(Image$$, PARTITION_METADATA_INDICATOR,
                                        $$RW$$Base);
        *len = (uintptr_t)&REGION_NAME(Image$$, PARTITION_METADATA_INDICATOR,
               $$RW$$Limit) - (uintptr_t)&REGION_NAME(Image$$,
               PARTITION_METADATA_INDICATOR, $$RW$$Base);
        break;
    default:
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    return TFM_HAL_SUCCESS;
}
