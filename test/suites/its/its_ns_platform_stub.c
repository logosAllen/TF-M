/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "flash_layout.h"
#include "tfm_its_hal.h"

void tfm_its_hal_fs_info(struct flash_fs_info_t *fs_info)
{
    /* This stub only needs to populate the max_asset_size element,
     * and should provide the same value as the actual HAL function.
     */
#ifdef ITS_MAX_ASSET_SIZE
    fs_info->max_asset_size = ITS_MAX_ASSET_SIZE;
#else
    fs_info->max_asset_size = 512;
#endif
}
