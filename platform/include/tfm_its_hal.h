/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_ITS_HAL_H__
#define __TFM_ITS_HAL_H__

#include <stdint.h>

struct flash_fs_info_t {
    /* TODO - move flash_dev here from struct its_flash_info_t */
    uint32_t flash_area_addr;
    uint32_t flash_area_size;
    uint16_t max_asset_size;
    uint16_t max_num_assets;
};

/**
 * \brief Retrieve the filesystem config for ITS.
 *
 * Note that this function should ensure that the values returned do
 * not result in a security compromise.
 *
 * \param[out] fs_info      Filesystem config information
 *
 * \return void
 */
void tfm_its_hal_fs_info(struct flash_fs_info_t *fs_info);

#endif /* __TFM_ITS_HAL_H__ */
