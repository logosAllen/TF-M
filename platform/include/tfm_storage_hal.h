/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_STORAGE_HAL_H__
#define __TFM_STORAGE_HAL_H__

#include <stdint.h>

/**
 * \brief Enumerates the available flash devices.
 *
 * \note The enumeration constants are used as array indexes. They should be
 *       sequential starting from zero to minimise the array size.
 */
enum its_flash_id_t {
    ITS_FLASH_ID_INTERNAL = 0,
    ITS_FLASH_ID_EXTERNAL,
};


/**
 * \struct flash_fs_info_t
 *
 * \brief Describes the flash area to be used.
 */
struct flash_fs_info_t {
    /* TODO - move flash_dev here from struct its_flash_info_t */
    uint32_t flash_area_addr; /**< Base address of the flash block */
    uint32_t flash_area_size; /**< Size in bytes of the flash block */
};


/**
 * \brief Retrieve the filesystem config for ITS or PS.
 *
 * Note that this function should ensure that the values returned do
 * not result in a security compromise.
 *
 * \param[in]  id           Identifier of the flash device
 * \param[out] fs_info      Filesystem config information
 *
 * \return void
 */
void tfm_storage_hal_fs_info(enum its_flash_id_t id,
                             struct flash_fs_info_t *fs_info);

#endif /* __TFM_STORAGE_HAL_H__ */
