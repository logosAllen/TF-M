/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "target_cfg.h"
#include "tfm_hal_isolation.h"

enum tfm_hal_status_t tfm_hal_set_up_spe_boundary(void)
{
    /* Configures non-secure memory spaces in the target */
    gtzc_init_cfg();
    sau_and_idau_cfg();
    pinmux_init_cfg();
    return TFM_HAL_SUCCESS;
}
