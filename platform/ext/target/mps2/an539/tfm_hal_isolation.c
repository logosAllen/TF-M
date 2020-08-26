/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "target_cfg.h"
#include "tfm_hal_mpu_common.h"
#include "tfm_hal_isolation.h"
#include "tfm_plat_defs.h"

extern enum tfm_plat_err_t tfm_setup_spe_static_boundaries(void);

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(void)
{
    /* Set up isolation boundaries between SPE and NSPE */
    sau_and_idau_cfg();

    err = ppc_init_cfg();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        ERROR_MSG("Error during initial PPC configuration!");
        return TFM_HAL_ERROR_GENERIC;
    }

    err = mpc_init_cfg();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        ERROR_MSG("Error during initial MPC configuration!");
        return TFM_HAL_ERROR_GENERIC;
    }

    /* Set up static isolation boundaries inside SPE */
    if (tfm_mpu_setup_spe_static_boundaries() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}
