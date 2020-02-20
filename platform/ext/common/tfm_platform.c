/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "flash_layout.h"
#include "target_cfg.h"
#include "tfm_its_hal.h"
#include "tfm_spm_hal.h"
#include "uart_stdout.h"

/* platform-specific hw initialization */
__WEAK enum tfm_plat_err_t tfm_spm_hal_post_init_platform(void)
{
    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t tfm_spm_hal_post_init(void)
{
    if (tfm_spm_hal_post_init_platform() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    __enable_irq();
    stdio_init();

    return TFM_PLAT_ERR_SUCCESS;
}

__WEAK void tfm_spm_hal_system_reset(void)
{
    NVIC_SystemReset();
}

__WEAK void tfm_its_hal_fs_info(struct flash_fs_info_t *fs_info)
{
    fs_info->flash_area_addr = ITS_FLASH_AREA_ADDR;
    fs_info->flash_area_size = ITS_FLASH_AREA_SIZE;
    fs_info->max_asset_size = ITS_MAX_ASSET_SIZE;
    fs_info->max_num_assets = ITS_NUM_ASSETS;
}

__WEAK void tfm_ps_hal_fs_info(struct flash_fs_info_t *fs_info)
{
    fs_info->flash_area_addr = PS_FLASH_AREA_ADDR;
    fs_info->flash_area_size = PS_FLASH_AREA_SIZE;
    fs_info->max_asset_size = PS_MAX_ASSET_SIZE;
    fs_info->max_num_assets = PS_NUM_ASSETS;
}
