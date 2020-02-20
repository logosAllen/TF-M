/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "flash_layout.h"
#include "tfm_hal_its.h"

__WEAK void tfm_hal_its_fs_info(struct flash_fs_info_t *fs_info)
{
    if (!fs_info) {
        return;
    }

    fs_info->flash_area_addr = ITS_FLASH_AREA_ADDR;
    fs_info->flash_area_size = ITS_FLASH_AREA_SIZE;
}
