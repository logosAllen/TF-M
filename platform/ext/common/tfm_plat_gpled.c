/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "tfm_plat_gpled.h"
#include "tfm_platform_api.h"

/*
 * The GPIO drivers are not supported for most of the platforms.
 */
__WEAK enum tfm_platform_err_t
tfm_plat_gpled_init(void)
{
    return TFM_PLATFORM_ERR_NOT_SUPPORTED;
}

__WEAK enum tfm_platform_err_t
tfm_plat_gpled_set(tfm_gpled_type_t type, tfm_gpled_state_t state)
{
    return TFM_PLATFORM_ERR_NOT_SUPPORTED;
}

