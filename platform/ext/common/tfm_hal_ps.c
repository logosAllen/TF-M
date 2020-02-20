/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "flash_layout.h"
#include "tfm_hal_ps.h"

__WEAK void tfm_hal_ps_fs_info(struct flash_fs_info_t *fs_info)
{
    if (!fs_info) {
        return;
    }

    fs_info->flash_area_addr = PS_FLASH_AREA_ADDR;
    fs_info->flash_area_size = PS_FLASH_AREA_SIZE;
}
