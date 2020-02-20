/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "its_flash.h"

#include "Driver_Flash.h"
#include "flash_layout.h"
#include "secure_fw/services/internal_trusted_storage/its_utils.h"
#include "secure_fw/services/internal_trusted_storage/flash_fs/its_flash_fs.h"

#ifndef ITS_FLASH_DEV_NAME
#error "ITS_FLASH_DEV_NAME must be defined by the target in flash_layout.h"
#endif

/* Need both or neither of ITS_FLASH_AREA_ADDR and ITS_FLASH_AREA_SIZE */
#if (defined(ITS_FLASH_AREA_ADDR) && !defined(ITS_FLASH_AREA_SIZE))
#error "ITS_FLASH_AREA_SIZE must be defined by the target in flash_layout.h"
#elif (!defined(ITS_FLASH_AREA_ADDR) && defined(ITS_FLASH_AREA_SIZE))
#error "ITS_FLASH_AREA_ADDR must be defined by the target in flash_layout.h"
#elif (!defined(ITS_FLASH_AREA_ADDR) && !defined(ITS_FLASH_AREA_SIZE))
/* Assume we'll get them from the platform at runtime */
#define RUNTIME_FLASH_AREA
#endif

/* Adjust to match the size of the flash device's physical erase unit */
#ifndef ITS_SECTOR_SIZE
#error "ITS_SECTOR_SIZE must be defined by the target in flash_layout.h"
#endif

/* Adjust so that the maximum required asset size will fit in one block */
#ifndef ITS_SECTORS_PER_BLOCK
#error "ITS_SECTORS_PER_BLOCK must be defined by the target in flash_layout.h"
#endif

/* Adjust to match the size of the flash device's physical program unit */
#ifndef ITS_FLASH_PROGRAM_UNIT
#error "ITS_FLASH_PROGRAM_UNIT must be defined by the target in flash_layout.h"
#elif (ITS_FLASH_PROGRAM_UNIT < 1 || ITS_FLASH_PROGRAM_UNIT > ITS_SECTOR_SIZE)
#error "ITS_FLASH_PROGRAM_UNIT must be between 1 and ITS_SECTOR_SIZE inclusive"
#elif (ITS_FLASH_PROGRAM_UNIT & (ITS_FLASH_PROGRAM_UNIT - 1) != 0)
#error "ITS_FLASH_PROGRAM_UNIT must be a power of two"
#endif

/* Include the correct flash interface implementation */
#ifdef ITS_RAM_FS
#include "its_flash_ram.h"
#define FLASH_INFO_INIT its_flash_ram_init
#define FLASH_INFO_READ its_flash_ram_read
#define FLASH_INFO_WRITE its_flash_ram_write
#define FLASH_INFO_FLUSH its_flash_ram_flush
#define FLASH_INFO_ERASE its_flash_ram_erase

#elif (ITS_FLASH_PROGRAM_UNIT <= 16)
#include "its_flash_nor.h"
#define FLASH_INFO_INIT its_flash_nor_init
#define FLASH_INFO_READ its_flash_nor_read
#define FLASH_INFO_WRITE its_flash_nor_write
#define FLASH_INFO_FLUSH its_flash_nor_flush
#define FLASH_INFO_ERASE its_flash_nor_erase

/* Require each file in the filesystem to be aligned to the program unit */
#define ITS_FLASH_ALIGNMENT ITS_FLASH_PROGRAM_UNIT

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
#define ITS_FLASH_ALIGNMENT 1
#endif

/* Calculate the block layout */
#define FLASH_INFO_BLOCK_SIZE (ITS_SECTOR_SIZE * ITS_SECTORS_PER_BLOCK)
#ifndef RUNTIME_FLASH_AREA
#define FLASH_INFO_NUM_BLOCKS (ITS_FLASH_AREA_SIZE / FLASH_INFO_BLOCK_SIZE)
#endif

/* Maximum file size */
#define FLASH_INFO_MAX_FILE_SIZE ITS_UTILS_ALIGN(ITS_MAX_ASSET_SIZE, \
                                                 ITS_FLASH_ALIGNMENT)

/* Maximum number of files */
#define FLASH_INFO_MAX_NUM_FILES ITS_NUM_ASSETS

/* Default value of each byte in the flash when erased */
#define FLASH_INFO_ERASE_VAL 0xFFU

#ifdef ITS_RAM_FS
#ifdef RUNTIME_FLASH_AREA
#error "ITS_FLASH_AREA_ADDR and ITS_FLASH_AREA_SIZE must be provided with ITS_RAM_FS"
#else
/* Allocate a static buffer to emulate storage in RAM */
static uint8_t its_block_data[FLASH_INFO_BLOCK_SIZE * FLASH_INFO_NUM_BLOCKS];
#define FLASH_INFO_DEV its_block_data
#endif /* RUNTIME_FLASH_AREA */
#else /* ITS_RAM_FS */
/* Import the CMSIS flash device driver */
extern ARM_DRIVER_FLASH ITS_FLASH_DEV_NAME;
#define FLASH_INFO_DEV &ITS_FLASH_DEV_NAME
#endif /* ITS_RAM_FS */

#ifdef RUNTIME_FLASH_AREA
#include "tfm_spm_hal.h"
/**
 * \brief Populate the flash_area_addr and block_size elements,
 *        by calling into the platform HAL.
 *
 * \param[in/out] info  Flash device information
 *
 * \return void
 * \return does not return if the flash_area_addr and/or num_blocks
 *         elements are unsuitable for the flash_fs.
 */
static void its_flash_complete_info(struct its_flash_info_t *info)
{
    size_t size;

    /* Ask the platform for the location and size */
    tfm_spm_hal_its_flash_block(&info->flash_area_addr,
                                &size);
    /* Derive num_blocks */
    info->num_blocks = size / info->block_size;

    /* Validate those parameters */
    /* This call will not return if the base/size don't work */
    its_flash_fs_validate_params(info);
}
#else
/**
 * \brief Dummy implementation that does nothing because the flash_area_addr
 *        and num_blocks elements already have their values.
 *
 * \param[in/out] info  Flash device information
 *
 * \return void
 */
static void its_flash_complete_info(struct its_flash_info_t *info)
{
    /* Nothing to do */
}
#endif

#ifndef RUNTIME_FLASH_AREA
const
#endif
struct its_flash_info_t its_flash_info_internal = {
    .complete = its_flash_complete_info,
    .init = FLASH_INFO_INIT,
    .read = FLASH_INFO_READ,
    .write = FLASH_INFO_WRITE,
    .flush = FLASH_INFO_FLUSH,
    .erase = FLASH_INFO_ERASE,
    .flash_dev = (void *)FLASH_INFO_DEV,
#ifdef RUNTIME_FLASH_AREA
    .flash_area_addr = 0,
#else
    .flash_area_addr = ITS_FLASH_AREA_ADDR,
#endif
    .sector_size = ITS_SECTOR_SIZE,
    .block_size = FLASH_INFO_BLOCK_SIZE,
#ifdef RUNTIME_FLASH_AREA
    .num_blocks = 0,
#else
    .num_blocks = FLASH_INFO_NUM_BLOCKS,
#endif
    .program_unit = ITS_FLASH_ALIGNMENT,
    .max_file_size = FLASH_INFO_MAX_FILE_SIZE,
    .max_num_files = FLASH_INFO_MAX_NUM_FILES,
    .erase_val = FLASH_INFO_ERASE_VAL,
};

/* Checks at compile time that the flash device configuration is valid */
#include \
"secure_fw/services/internal_trusted_storage/flash_fs/its_flash_fs_check_info.h"
