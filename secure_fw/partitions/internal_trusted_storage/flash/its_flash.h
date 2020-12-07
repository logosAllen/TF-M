/*
 * Copyright (c) 2017-2021, Arm Limited. All rights reserved.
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
#define ITS_FLASH_OPS its_flash_fs_ops_ram

#ifndef ITS_RAM_FS_SIZE
#error "ITS_RAM_FS_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static buffer to emulate storage in RAM */
static uint8_t its_block_data[ITS_RAM_FS_SIZE];
#define ITS_FLASH_DEV its_block_data

#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT

#elif (TFM_HAL_ITS_PROGRAM_UNIT > 16)
#include "its_flash_nand.h"
#define ITS_FLASH_OPS its_flash_fs_ops_nand

#ifndef ITS_FLASH_NAND_BUF_SIZE
#error "ITS_FLASH_NAND_BUF_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static write buffer */
static uint8_t its_write_buf[ITS_FLASH_NAND_BUF_SIZE];
static struct its_flash_nand_dev_t its_flash_nand_dev = {
    .driver = &TFM_HAL_ITS_FLASH_DRIVER,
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
#define ITS_FLASH_OPS its_flash_fs_ops_nor

#define ITS_FLASH_DEV TFM_HAL_ITS_FLASH_DRIVER

/* Require each file in the filesystem to be aligned to the program unit */
#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT
#endif

/* Include the correct flash interface implementation for PS */
#ifdef TFM_PARTITION_PROTECTED_STORAGE
#ifdef PS_RAM_FS
#include "its_flash_ram.h"
#define PS_FLASH_OPS its_flash_fs_ops_ram

#ifndef PS_RAM_FS_SIZE
#error "PS_RAM_FS_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static buffer to emulate storage in RAM */
static uint8_t ps_block_data[PS_RAM_FS_SIZE];
#define PS_FLASH_DEV ps_block_data

#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT

#elif (TFM_HAL_PS_PROGRAM_UNIT > 16)
#include "its_flash_nand.h"
#define PS_FLASH_OPS its_flash_fs_ops_nand

#ifndef PS_FLASH_NAND_BUF_SIZE
#error "PS_FLASH_NAND_BUF_SIZE must be defined by the target in flash_layout.h"
#endif
/* Allocate a static write buffer */
static uint8_t ps_write_buf[PS_FLASH_NAND_BUF_SIZE];
static struct its_flash_nand_dev_t ps_flash_nand_dev = {
    .driver = &TFM_HAL_PS_FLASH_DRIVER,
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
#define PS_FLASH_OPS its_flash_fs_ops_nor

#define PS_FLASH_DEV TFM_HAL_PS_FLASH_DRIVER

/* Require each file in the filesystem to be aligned to the program unit */
#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT
#endif
#else /* TFM_PARTITION_PROTECTED_STORAGE */
#define PS_FLASH_ALIGNMENT 1
#endif /* TFM_PARTITION_PROTECTED_STORAGE */

/**
 * \brief Provides a compile-time constant for the maximum program unit required
 *        by any flash device that can be accessed through this interface.
 */
#define ITS_FLASH_MAX_ALIGNMENT ITS_UTILS_MAX(ITS_FLASH_ALIGNMENT, \
                                              PS_FLASH_ALIGNMENT)

#endif /* __ITS_FLASH_H__ */
