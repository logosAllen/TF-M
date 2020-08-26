/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cy_device.h"
#include "target_cfg.h"
#include "tfm_api.h"
#include "tfm_hal_isolation.h"
#include "tfm_multi_core.h"
#include "tfm_plat_defs.h"

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(void)
{
    Cy_PDL_Init(CY_DEVICE_CFG);
    smpu_init_cfg();
    ppu_init_cfg();
    bus_masters_cfg();

    return TFM_HAL_SUCCESS;
}

enum tfm_hal_status_t tfm_hal_memory_has_access(uintptr_t base,
                                                size_t size,
                                                uint32_t attr)
{
    uint8_t flags = 0;
    enum tfm_status_e status;

    if (attr & TFM_HAL_ACCESS_UNPRIVILEGED) {
        flags |= MEM_CHECK_MPU_UNPRIV;
    }

    if (attr & TFM_HAL_ACCESS_NS) {
        flags |= MEM_CHECK_NONSECURE;
    }

    if (attr & TFM_HAL_ACCESS_WRITABLE && attr & TFM_HAL_ACCESS_READABLE) {
        flags |= MEM_CHECK_MPU_READWRITE;
    } else if (attr & TFM_HAL_ACCESS_READABLE) {
        flags |= MEM_CHECK_MPU_READ;
    } else {
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    status = tfm_has_access_to_region((const void *)base, size, flags);
    if (status != TFM_SUCCESS) {
         return TFM_HAL_ERROR_MEM_FAULT;
    }

    return TFM_HAL_SUCCESS;
}
