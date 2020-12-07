/*
 * Copyright (c) 2017-2020, Arm Limited. All rights reserved.
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ITS_FLASH_H__
#define __ITS_FLASH_H__

#include "tfm_hal_its.h"
#include "tfm_hal_ps.h"

/* Include the correct flash interface implementation for ITS */
#ifdef ITS_RAM_FS
#include "its_flash_ram.h"
#define ITS_FLASH_INIT its_flash_ram_init
#define ITS_FLASH_READ its_flash_ram_read
#define ITS_FLASH_WRITE its_flash_ram_write
#define ITS_FLASH_FLUSH its_flash_ram_flush
#define ITS_FLASH_ERASE its_flash_ram_erase

#ifndef ITS_RAM_FS_SIZE
#error "ITS_RAM_FS_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static buffer to emulate storage in RAM */
static uint8_t its_block_data[ITS_RAM_FS_SIZE];
#define ITS_FLASH_DEV its_block_data

#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT

#elif (TFM_HAL_ITS_PROGRAM_UNIT > 16)
#include "its_flash_nand.h"
#define ITS_FLASH_INIT its_flash_nand_init
#define ITS_FLASH_READ its_flash_nand_read
#define ITS_FLASH_WRITE its_flash_nand_write
#define ITS_FLASH_FLUSH its_flash_nand_flush
#define ITS_FLASH_ERASE its_flash_nand_erase

#ifndef ITS_FLASH_NAND_BUF_SIZE
#error "ITS_FLASH_NAND_BUF_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static write buffer */
static uint8_t its_write_buf[ITS_FLASH_NAND_BUF_SIZE];
static struct its_flash_nand_dev_t its_flash_nand_dev = {
    .dev = &TFM_HAL_ITS_FLASH_DEV,
    .buf_block_id = ITS_BLOCK_INVALID_ID,
    .write_buf = its_write_buf,
    .buf_size = sizeof(its_write_buf),
};
#define ITS_FLASH_DEV its_flash_nand_dev

/* The flash block is programmed in one shot, so no filesystem alignment is
 * required.
 */
#define ITS_FLASH_ALIGNMENT 1

#else
#include "its_flash_nor.h"
#define ITS_FLASH_INIT its_flash_nor_init
#define ITS_FLASH_READ its_flash_nor_read
#define ITS_FLASH_WRITE its_flash_nor_write
#define ITS_FLASH_FLUSH its_flash_nor_flush
#define ITS_FLASH_ERASE its_flash_nor_erase

#define ITS_FLASH_DEV TFM_HAL_ITS_FLASH_DEV

/* Require each file in the filesystem to be aligned to the program unit */
#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT
#endif

/* Include the correct flash interface implementation for PS */
#ifdef PS_RAM_FS
#include "its_flash_ram.h"
#define PS_FLASH_INIT its_flash_ram_init
#define PS_FLASH_READ its_flash_ram_read
#define PS_FLASH_WRITE its_flash_ram_write
#define PS_FLASH_FLUSH its_flash_ram_flush
#define PS_FLASH_ERASE its_flash_ram_erase

#ifndef PS_RAM_FS_SIZE
#error "PS_RAM_FS_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static buffer to emulate storage in RAM */
static uint8_t ps_block_data[PS_RAM_FS_SIZE];
#define PS_FLASH_DEV ps_block_data

#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT

#elif (TFM_HAL_PS_PROGRAM_UNIT > 16)
#include "its_flash_nand.h"
#define PS_FLASH_INIT its_flash_nand_init
#define PS_FLASH_READ its_flash_nand_read
#define PS_FLASH_WRITE its_flash_nand_write
#define PS_FLASH_FLUSH its_flash_nand_flush
#define PS_FLASH_ERASE its_flash_nand_erase

#ifndef PS_FLASH_NAND_BUF_SIZE
#error "PS_FLASH_NAND_BUF_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static write buffer */
static uint8_t ps_write_buf[PS_FLASH_NAND_BUF_SIZE];
static struct its_flash_nand_dev_t ps_flash_nand_dev = {
    .dev = &TFM_HAL_PS_FLASH_DEV,
    .buf_block_id = ITS_BLOCK_INVALID_ID,
    .write_buf = ps_write_buf,
    .buf_size = sizeof(ps_write_buf),
};
#define PS_FLASH_DEV ps_flash_nand_dev


/* The flash block is programmed in one shot, so no filesystem alignment is
 * required.
 */
#define PS_FLASH_ALIGNMENT 1

#else
#include "its_flash_nor.h"
#define PS_FLASH_INIT its_flash_nor_init
#define PS_FLASH_READ its_flash_nor_read
#define PS_FLASH_WRITE its_flash_nor_write
#define PS_FLASH_FLUSH its_flash_nor_flush
#define PS_FLASH_ERASE its_flash_nor_erase

#define PS_FLASH_DEV TFM_HAL_PS_FLASH_DEV

/* Require each file in the filesystem to be aligned to the program unit */
#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT
#endif

/**
 * \brief Provides a compile-time constant for the maximum program unit required
 *        by any flash device that can be accessed through this interface.
 */
#define ITS_FLASH_MAX_ALIGNMENT ITS_UTILS_MAX(ITS_FLASH_ALIGNMENT, \
                                              PS_FLASH_ALIGNMENT)

#endif /* __ITS_FLASH_H__ */
