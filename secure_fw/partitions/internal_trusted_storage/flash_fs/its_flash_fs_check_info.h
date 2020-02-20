/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file its_flash_fs_check_info.h
 *
 * \brief Checks at compile time that the flash device configuration is valid.
 *        Should be included after defining the flash info parameters for a
 *        flash device.
 */

#ifndef __ITS_FLASH_FS_CHECK_INFO_H__
#define __ITS_FLASH_FS_CHECK_INFO_H__

#include "its_flash_fs_mblock.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ITS_BLOCK_META_HEADER_SIZE  sizeof(struct its_metadata_block_header_t)
#define ITS_BLOCK_METADATA_SIZE     sizeof(struct its_block_meta_t)
#define ITS_FILE_METADATA_SIZE      sizeof(struct its_file_meta_t)

/* It is not required that all files fit in ITS flash area at the same time.
 * So, it is possible that a create action fails because flash is full.
 * However, the larger file must have enough space in the ITS flash area to be
 * created, at least, when the ITS flash area is empty.
 */
/* Checks at compile time if the largest file fits in the data area */
ITS_UTILS_BOUND_CHECK(LARGEST_ITS_FILE_NOT_FIT_IN_DATA_BLOCK,
                      FLASH_INFO_MAX_FILE_SIZE, FLASH_INFO_BLOCK_SIZE);

#ifdef __cplusplus
}
#endif

#endif /* __ITS_FLASH_FS_CHECK_INFO_H__ */
