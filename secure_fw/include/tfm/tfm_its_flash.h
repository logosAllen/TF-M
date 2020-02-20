/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_ITS_FLASH_H__
#define __TFM_ITS_FLASH_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief flash filesystem configuration structure
 *
 */
struct flash_fs_info_t {
    /* TODO - move flash_dev here from struct its_flash_info_t */
    uint32_t flash_area_addr; /**< base address of the flash region */
    uint32_t flash_area_size; /**< size in bytes of the flash region */
};

#ifdef __cplusplus
}
#endif

#endif /* __TFM_ITS_FLASH_H__ */
