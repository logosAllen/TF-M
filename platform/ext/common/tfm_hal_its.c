/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_hal_its.h"

#include "cmsis_compiler.h"
#include "flash_layout.h"

/* The base address of the dedicated flash area for ITS */
#ifndef TFM_HAL_ITS_FLASH_AREA_ADDR
#error "TFM_HAL_ITS_FLASH_AREA_ADDR must be defined by the target in flash_layout.h"
#endif

/* The size of the dedicated flash area for ITS */
#ifndef TFM_HAL_ITS_FLASH_AREA_SIZE
#error "TFM_HAL_ITS_FLASH_AREA_SIZE must be defined by the target in flash_layout.h"
#endif

/* The number of physical flash erase sectors per logical FS erase block. Adjust
 * so that the maximum required asset size will fit in one logical block.
 */
#ifndef TFM_HAL_ITS_SECTORS_PER_BLOCK
#error "TFM_HAL_ITS_SECTORS_PER_BLOCK must be defined by the target in flash_layout.h"
#endif

__WEAK void tfm_hal_its_fs_info(uint32_t *flash_area_addr,
                                size_t *flash_area_size,
                                uint8_t *sectors_per_block)
{
    if (!flash_area_addr || !flash_area_size || !sectors_per_block) {
        return;
    }

    *flash_area_addr = TFM_HAL_ITS_FLASH_AREA_ADDR;
    *flash_area_size = TFM_HAL_ITS_FLASH_AREA_SIZE;
    *sectors_per_block = TFM_HAL_ITS_SECTORS_PER_BLOCK;
}
