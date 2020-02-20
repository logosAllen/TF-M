/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_ITS_H__
#define __TFM_HAL_ITS_H__

#include <stdint.h>

/**
 * \brief flash filesystem configuration structure
 *
 */
struct flash_fs_info_t {
    /* TODO - move flash_dev here from struct its_flash_info_t */
    uint32_t flash_area_addr; /**< base address of the flash region */
    uint32_t flash_area_size; /**< size in bytes of the flash region */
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
 * If an error is detected within this function, is should leave the
 * content of fs_info unchanged.
 */
void tfm_hal_its_fs_info(struct flash_fs_info_t *fs_info);

#endif /* __TFM_HAL_ITS_H__ */
