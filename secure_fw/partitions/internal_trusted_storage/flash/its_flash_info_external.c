/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "its_flash.h"

#include "Driver_Flash.h"
#include "flash_layout.h"
#include "its_utils.h"
#include "ps_object_defs.h"
#include "tfm_ps_hal.h"
#include "flash_fs/its_flash_fs.h"

#ifndef PS_FLASH_DEV_NAME
#error "PS_FLASH_DEV_NAME must be defined by the target in flash_layout.h"
#endif

/* Adjust to match the size of the flash device's physical erase unit */
#ifndef PS_SECTOR_SIZE
#error "PS_SECTOR_SIZE must be defined by the target in flash_layout.h"
#endif

/* Adjust so that the maximum required asset size will fit in one block */
#ifndef PS_SECTORS_PER_BLOCK
#error "PS_SECTORS_PER_BLOCK must be defined by the target in flash_layout.h"
#endif

/* Adjust to match the size of the flash device's physical program unit */
#ifndef PS_FLASH_PROGRAM_UNIT
#error "PS_FLASH_PROGRAM_UNIT must be defined by the target in flash_layout.h"
#elif (PS_FLASH_PROGRAM_UNIT < 1 || PS_FLASH_PROGRAM_UNIT > PS_SECTOR_SIZE)
#error "PS_FLASH_PROGRAM_UNIT must be between 1 and PS_SECTOR_SIZE inclusive"
#elif (PS_FLASH_PROGRAM_UNIT & (PS_FLASH_PROGRAM_UNIT - 1) != 0)
#error "PS_FLASH_PROGRAM_UNIT must be a power of two"
#endif

/* Include the correct flash interface implementation */
#if (PS_FLASH_PROGRAM_UNIT <= 16)
#include "its_flash_nor.h"
#define FLASH_INFO_INIT its_flash_nor_init
#define FLASH_INFO_READ its_flash_nor_read
#define FLASH_INFO_WRITE its_flash_nor_write
#define FLASH_INFO_FLUSH its_flash_nor_flush
#define FLASH_INFO_ERASE its_flash_nor_erase

/* Require each file in the filesystem to be aligned to the program unit */
#define PS_FLASH_ALIGNMENT PS_FLASH_PROGRAM_UNIT

#else
#include "its_flash_nand.h"
#define FLASH_INFO_INIT its_flash_nand_init
#define FLASH_INFO_READ its_flash_nand_read
#define FLASH_INFO_WRITE its_flash_nand_write
#define FLASH_INFO_FLUSH its_flash_nand_flush
#define FLASH_INFO_ERASE its_flash_nand_erase

/* The flash block is programmed in one shot, so no filesystem alignment is
 * required.
 */
#define PS_FLASH_ALIGNMENT 1
#endif

/* Calculate the block layout */
#define FLASH_INFO_BLOCK_SIZE (PS_SECTOR_SIZE * PS_SECTORS_PER_BLOCK)

/* Maximum file size */
#define FLASH_INFO_MAX_FILE_SIZE ITS_UTILS_ALIGN(PS_MAX_OBJECT_SIZE, \
                                                 PS_FLASH_ALIGNMENT)

/* Maximum number of files */
#define FLASH_INFO_MAX_NUM_FILES PS_MAX_NUM_OBJECTS

/* Default value of each byte in the flash when erased */
#define FLASH_INFO_ERASE_VAL 0xFFU

/* Import the CMSIS flash device driver */
extern ARM_DRIVER_FLASH PS_FLASH_DEV_NAME;
#define FLASH_INFO_DEV &PS_FLASH_DEV_NAME

/**
 * \brief Populate the block_info struct by calling into the platform HAL.
 *
 * \param[in]  info        Flash device information
 * \param[out] block_info  Flash block information
 *
 * \return Returns PSA_SUCCESS if the filesystem is configured correctly.
 *         Otherwise, it returns PSA_ERROR_STORAGE_FAILURE.
 */
static psa_status_t ps_flash_populate_info(
                                     const struct its_flash_info_t *info,
                                     struct its_flash_block_info_t *block_info)
{
    size_t size;

    /* Ask the platform for the location and size */
    tfm_ps_hal_flash_block(&block_info->flash_area_addr,
                           &size);
    /* Derive num_blocks */
    block_info->num_blocks = size / info->block_size;

    /* Check that the parameters are compatible */
    return its_flash_fs_validate_params(info, block_info);
}

const struct its_flash_info_t its_flash_info_external = {
    .populate = ps_flash_populate_info,
    .init = FLASH_INFO_INIT,
    .read = FLASH_INFO_READ,
    .write = FLASH_INFO_WRITE,
    .flush = FLASH_INFO_FLUSH,
    .erase = FLASH_INFO_ERASE,
    .flash_dev = (void *)FLASH_INFO_DEV,
    .sector_size = PS_SECTOR_SIZE,
    .block_size = FLASH_INFO_BLOCK_SIZE,
    .program_unit = PS_FLASH_ALIGNMENT,
    .max_file_size = FLASH_INFO_MAX_FILE_SIZE,
    .max_num_files = FLASH_INFO_MAX_NUM_FILES,
    .erase_val = FLASH_INFO_ERASE_VAL,
};

/* Checks at compile time that the flash device configuration is valid */
#include \
"secure_fw/partitions/internal_trusted_storage/flash_fs/its_flash_fs_check_info.h"
