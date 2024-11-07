/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DCSU_H__
#define __DCSU_H__

#include <stdint.h>
#include <stddef.h>

#include "dcsu_hal.h"

#if TFM_UNIQUE_ERROR_CODES == 1
#include "error_codes_mapping.h"
#else
#define DCSU_ERROR_BASE 0x1u
#endif /* TFM_UNIQUE_ERROR_CODES */

#ifdef __cplusplus
extern "C" {
#endif

enum dcsu_rx_command {
    DCSU_RX_COMMAND_NOP,
    DCSU_RX_COMMAND_GENERATE_SOC_UNIQUE_ID,
    DCSU_RX_COMMAND_WRITE_SOC_AREA,
    DCSU_RX_COMMAND_COMPUTE_INTEGRITY_CHECK_SOC_AREA,
    DCSU_RX_COMMAND_WRITE_DATA,
    DCSU_RX_COMMAND_COMMIT_WRITE,
};

enum dcsu_tx_command {
    DCSU_TX_COMMAND_NOP,
    DCSU_TX_COMMAND_WRITE_DATA,
};

/**
 * \brief Arm Integrity Checker error enumeration types
 */
enum dcsu_error_t {
    DCSU_ERROR_NONE = 0x0u,
    DCSU_ERROR_NO_COMMAND_PENDING = DCSU_ERROR_BASE,
    DCSU_ERROR_INVALID_COMMAND,
    DCSU_ERROR_READ_DATA_UNEXPECTED_COMMAND,
    DCSU_ERROR_WRITE_BUFFER_FULL,

    DCSU_ERROR_RX_HAL_BASE,
    DCSU_ERROR_RX_HAL_MAX = DCSU_ERROR_RX_HAL_BASE + _DCSU_RX_HAL_ERROR_MAX,

    DCSU_ERROR_TX_HAL_BASE,
    DCSU_ERROR_TX_HAL_MAX = DCSU_ERROR_TX_HAL_BASE + _DCSU_TX_HAL_ERROR_MAX,
};

/**
 * \brief COMMIT_WRITE command handler
 */
typedef enum dcsu_rx_hal_error_t(*dcsu_commit_write_handler_t)(uint32_t *rx_buf, size_t rx_buf_len);

/**
 * \brief ARM DCSU device configuration structure
 */
struct dcsu_dev_cfg_t {
    const uintptr_t base; /*!< DCSU base address */
};

/**
 * \brief ARM DCSU device structure
 */
struct dcsu_dev_t {
    const struct dcsu_dev_cfg_t *const cfg; /* DCSU configuration */

    uint32_t *rx_buf;
    size_t rx_buf_len;
    dcsu_commit_write_handler_t handler;
};

enum dcsu_error_t dcsu_init(struct dcsu_dev_t *dev, uint32_t *rx_buf, size_t rx_buf_len,
                            dcsu_commit_write_handler_t handler);

enum dcsu_error_t dcsu_handle_rx_command(struct dcsu_dev_t *dev);

enum dcsu_error_t dcsu_write_data(struct dcsu_dev_t *dev, uint32_t *data_buf, size_t data_size);

enum dcsu_error_t dcsu_finish(struct dcsu_dev_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* __DCSU_H__ */
