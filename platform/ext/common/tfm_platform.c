/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "target_cfg.h"
#include "platform/include/tfm_spm_hal.h"

__WEAK enum tfm_plat_err_t tfm_spm_hal_post_platform_init(void)
{
    __enable_irq();
    stdio_init();
    return TFM_PLAT_ERR_SUCCESS;
}
