/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file its_flash_nand.h
 *
 * \brief Implementations of the flash interface functions for a NAND flash
 *        device. See flash_fs/its_flash_fs.h for full documentation
 *        of functions.
 */

#ifndef __ITS_FLASH_NAND_H__
#define __ITS_FLASH_NAND_H__

#include "flash_fs/its_flash_fs.h"
#include "driver/Driver_Flash.h"

#ifdef __cplusplus
extern "C" {
#endif

struct its_flash_nand_dev_t {
    ARM_DRIVER_FLASH *dev;
    uint32_t buf_block_id;
    uint8_t *write_buf;
    size_t buf_size;
};

/**
 * \brief Initialize the Flash Interface.
 */
psa_status_t its_flash_nand_init(const struct its_flash_fs_config_t *cfg);

/**
 * \brief Reads block data from the position specified by block ID and offset.
 */
psa_status_t its_flash_nand_read(const struct its_flash_fs_config_t *cfg,
                                 uint32_t block_id, uint8_t *buff,
                                 size_t offset, size_t size);

/**
 * \brief Writes block data to the position specified by block ID and offset.
 */
psa_status_t its_flash_nand_write(const struct its_flash_fs_config_t *cfg,
                                  uint32_t block_id, const uint8_t *buff,
                                  size_t offset, size_t size);

/**
 * \brief Flushes modifications to a block to flash.
 */
psa_status_t its_flash_nand_flush(const struct its_flash_fs_config_t *cfg);

/**
 * \brief Erases block ID data.
 */
psa_status_t its_flash_nand_erase(const struct its_flash_fs_config_t *cfg,
                                  uint32_t block_id);

#ifdef __cplusplus
}
#endif

#endif /* __ITS_FLASH_NAND_H__ */
