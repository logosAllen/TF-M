/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "region.h"
#include "tfm_spm_hal.h"
#include "hal/tfm_hal_platform.h"
#include "log/tfm_assert.h"

REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit);
REGION_DECLARE(Image$$, TFM_UNPRIV_DATA, $$RW$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_DATA, $$RW$$Limit);

tfm_hal_status_t tfm_hal_get_meminfo(uint32_t type, uintptr_t *base,
                                     size_t *len)
{
    TFM_ASSERT(base != NULL);
    TFM_ASSERT(len != NULL);

    switch (type) {
    case TFM_HAL_MEMINFO_TYPE_S_ENTRIES:
        *base = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
        *len = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit) -
               (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
        break;
    case TFM_HAL_MEMINFO_TYPE_NS_ENTRY:
        *base = (uintptr_t)tfm_spm_hal_get_ns_entry_point();
        *len = sizeof(*base);
        break;
    case TFM_HAL_MEMINFO_TYPE_PARTITION_RUNTIME_META:
        *base = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_DATA, $$RW$$Base);
        *len = (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_DATA, $$RW$$Limit) -
               (uintptr_t)&REGION_NAME(Image$$, TFM_UNPRIV_DATA, $$RW$$Base);
        break;
    default:
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    return TFM_HAL_SUCCESS;
}

