/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "Driver_Common.h"
#include "target_cfg.h"
#include "tfm_hal_mpu_common.h"
#include "tfm_hal_isolation.h"
#include "tfm_plat_defs.h"

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(void)
{
    int32_t ret = ARM_DRIVER_OK;

    /* Set up isolation boundaries between SPE and NSPE */
    sau_and_idau_cfg();

    ret = ahb_secure_control_memory_init();
    if (ret != ARM_DRIVER_OK) {
        return TFM_HAL_ERROR_GENERIC;
    }

    ret = ahb_secure_control_peripheral_init();
    if (ret != ARM_DRIVER_OK) {
        return TFM_HAL_ERROR_GENERIC;
    }

    /* Set up static isolation boundaries inside SPE */
    if (tfm_mpu_setup_spe_static_boundaries() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}
