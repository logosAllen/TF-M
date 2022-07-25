/*
 * Copyright (c) 2017-2021, Arm Limited. All rights reserved.
 * Copyright (c) 2020-2022 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ITS_FLASH_H__
#define __ITS_FLASH_H__

#include "its_flash_hal.h"
#include "its_utils.h"
#include "tfm_hal_its.h"
#include "tfm_hal_ps.h"

/* Include the correct flash interface implementation for ITS */
#ifdef ITS_RAM_FS
/* RAM FS: use a buffer to emulate storage in RAM */
#include "its_flash_ram.h"
extern const struct its_flash_ram_dev_t its_flash_ram_dev;
#define ITS_FLASH_DEV &its_flash_ram_dev
#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT
#define ITS_FLASH_OPS its_flash_fs_ops_ram

#else /* ITS_RAM_FS */

/* ITS flash driver instance context (\ref its_flash_config_t.context) for ITS */
#ifndef TFM_HAL_ITS_FLASH_DRIVER
#error "TFM_HAL_ITS_FLASH_DRIVER must be defined by the target in flash_layout.h"
#endif

#if defined(TFM_HAL_ITS_FLASH_OPS)
/* Custom flash driver for ITS is defined through
 * TFM_HAL_ITS_FLASH_OPS - `const struct its_flash_ops_t` implementation of
 *      ITS flash operations
 * TFM_HAL_ITS_FLASH_DRIVER - this variable is assigned to
 *      \ref its_flash_config_t.context of ITS flash driver instance configuration.
 * TFM_HAL_ITS_FLASH_DRIVER_TYPE - type of \ref TFM_HAL_ITS_FLASH_DRIVER
 */
#ifndef TFM_HAL_ITS_FLASH_DRIVER_TYPE
#error "TFM_HAL_ITS_FLASH_DRIVER_TYPE must be defined for custom TFM_HAL_ITS_FLASH_OPS"
#endif

extern TFM_HAL_ITS_FLASH_DRIVER_TYPE TFM_HAL_ITS_FLASH_DRIVER;
extern const struct its_flash_ops_t TFM_HAL_ITS_FLASH_OPS;

#define ITS_FLASH_DEV &TFM_HAL_ITS_FLASH_DRIVER
#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT
#define ITS_FLASH_OPS TFM_HAL_ITS_FLASH_OPS

#elif (TFM_HAL_ITS_PROGRAM_UNIT > 16)
/* NAND flash: each filesystem block is buffered and then programmed in one
 * shot, so no filesystem data alignment is required.
 */
#include "its_flash_nand.h"
/* The CMSIS flash driver used by ITS flash driver for ITS. */
extern ARM_DRIVER_FLASH TFM_HAL_ITS_FLASH_DRIVER;
extern struct its_flash_nand_dev_t its_flash_nand_dev;
#define ITS_FLASH_DEV &its_flash_nand_dev
#define ITS_FLASH_ALIGNMENT 1
#define ITS_FLASH_OPS its_flash_ops_nand

#else
/* NOR flash: no write buffering, require each file in the filesystem to be
 * aligned to the program unit.
 */
#include "its_flash_nor.h"
/* The CMSIS flash driver used by ITS flash driver for ITS. */
extern ARM_DRIVER_FLASH TFM_HAL_ITS_FLASH_DRIVER;
#define ITS_FLASH_DEV &TFM_HAL_ITS_FLASH_DRIVER
#define ITS_FLASH_ALIGNMENT TFM_HAL_ITS_PROGRAM_UNIT
#define ITS_FLASH_OPS its_flash_ops_nor
#endif
#endif /* ITS_RAM_FS */

/* Include the correct flash interface implementation for PS */
#ifdef TFM_PARTITION_PROTECTED_STORAGE
#ifdef PS_RAM_FS
/* RAM FS: use a buffer to emulate storage in RAM */
#include "its_flash_ram.h"
extern const struct its_flash_ram_dev_t ps_flash_ram_dev;
#define PS_FLASH_DEV &ps_flash_ram_dev
#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT
#define PS_FLASH_OPS its_flash_fs_ops_ram

#else /* PS_RAM_FS */

/* ITS flash driver instance context (\ref its_flash_config_t.context) for PS */
#ifndef TFM_HAL_PS_FLASH_DRIVER
#error "TFM_HAL_PS_FLASH_DRIVER must be defined by the target in flash_layout.h"
#endif

#if defined(TFM_HAL_PS_FLASH_OPS)
/* Custom flash driver for Protection Storage is defined through
 * TFM_HAL_PS_FLASH_OPS - `const struct its_flash_ops_t` implementation of
 *      ITS flash operations
 * TFM_HAL_PS_FLASH_DRIVER - this variable is assigned to
 *      \ref its_flash_config_t.context of PS flash driver instance configuration.
 * TFM_HAL_PS_FLASH_DRIVER_TYPE - type of \ref TFM_HAL_PS_FLASH_DRIVER
 */
#ifndef TFM_HAL_PS_FLASH_DRIVER_TYPE
#error "TFM_HAL_PS_FLASH_DRIVER_TYPE must be defined for custom TFM_HAL_PS_FLASH_OPS"
#endif

extern TFM_HAL_PS_FLASH_DRIVER_TYPE TFM_HAL_PS_FLASH_DRIVER;
extern const struct its_flash_ops_t TFM_HAL_PS_FLASH_OPS;

#define PS_FLASH_DEV &TFM_HAL_PS_FLASH_DRIVER
#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT
#define PS_FLASH_OPS TFM_HAL_PS_FLASH_OPS

#elif (TFM_HAL_PS_PROGRAM_UNIT > 16)
/* NAND flash: each filesystem block is buffered and then programmed in one
 * shot, so no filesystem data alignment is required.
 */
#include "its_flash_nand.h"
/* The CMSIS flash driver used by ITS flash driver for PS. */
extern ARM_DRIVER_FLASH TFM_HAL_PS_FLASH_DRIVER;
extern struct its_flash_nand_dev_t ps_flash_nand_dev;
#define PS_FLASH_DEV &ps_flash_nand_dev
#define PS_FLASH_ALIGNMENT 1
#define PS_FLASH_OPS its_flash_ops_nand

#else
/* NOR flash: no write buffering, require each file in the filesystem to be
 * aligned to the program unit.
 */
#include "its_flash_nor.h"
/* The CMSIS flash driver used by ITS flash driver for PS. */
extern ARM_DRIVER_FLASH TFM_HAL_PS_FLASH_DRIVER;
#define PS_FLASH_DEV &TFM_HAL_PS_FLASH_DRIVER
#define PS_FLASH_ALIGNMENT TFM_HAL_PS_PROGRAM_UNIT
#define PS_FLASH_OPS its_flash_ops_nor
#endif
#endif /* PS_RAM_FS */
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
