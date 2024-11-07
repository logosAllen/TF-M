/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DCSU_DRV_H__
#define __DCSU_DRV_H__

#include <stdint.h>
#include <stddef.h>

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
    DCSU_TX_COMMAND_EXPORT_DATA,
};

/**
 * \brief Arm Integrity Checker recieved message error codes
 */
enum dcsu_rx_msg_error_t {
    DCSU_RX_MSG_ERROR_SUCCESS = 0x1,
    DCSU_RX_MSG_ERROR_OTP_ALREADY_WRITTEN = 0x2,
    DCSU_RX_MSG_ERROR_OTP_WRITE_FAILED = 0x3,
    DCSU_RX_MSG_ERROR_SOC_UID_NOT_GENERATED = 0x4,
    DCSU_RX_MSG_ERROR_INVALID_NUM_WORDS = 0x5,
    DCSU_RX_MSG_ERROR_OFFSET_TOO_LARGE = 0x6,
    DCSU_RX_MSG_ERROR_OFFSET_INVALID = 0x7,
    DCSU_RX_MSG_ERROR_SIZE_TOO_LARGE = 0x8,

    DCSU_RX_MSG_ERROR_BUFFER_NOT_SET_UP = 0xF0,
    DCSU_RX_MSG_ERROR_COMMIT_HANDLER_NOT_SET_UP = 0xF1,
    DCSU_RX_MSG_ERROR_UNEXPECTED_COMMAND = 0xF2,
    DCSU_RX_MSG_ERROR_INVALID_COMMAND = 0xFF,
    _DCSU_RX_MSG_ERROR_MAX,
};

/**
 * \brief Arm Integrity Checker transmitted message error codes
 */
enum dcsu_tx_msg_error_t {
    DCSU_TX_MSG_ERROR_SUCCESS = 0x1,
    DCSU_TX_MSG_ERROR_GENERIC_FAILURE = 0x2,
    _DCSU_TX_MSG_ERROR_MAX,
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
    DCSU_ERR_WRITE_DATA_INVALID_ALIGNMENT,
    DCSU_ERR_WRITE_DATA_INVALID_SIZE,
    DCSU_ERROR_SW_STATUS_INVALID_IDX,

    DCSU_ERROR_RX_MSG_BASE,
    DCSU_ERROR_RX_MSG_MAX = DCSU_ERROR_RX_MSG_BASE + _DCSU_RX_MSG_ERROR_MAX,

    DCSU_ERROR_TX_MSG_BASE,
    DCSU_ERROR_TX_MSG_MAX = DCSU_ERROR_TX_MSG_BASE + _DCSU_TX_MSG_ERROR_MAX,
};

/**
 * \brief COMMIT_WRITE command handler
 */
typedef enum dcsu_rx_msg_error_t(*dcsu_commit_write_handler_t)(uint8_t *rx_buf, size_t rx_buf_len);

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

    uint8_t *rx_buf;
    size_t rx_buf_len;
    size_t rx_buf_offset;
    dcsu_commit_write_handler_t handler;
};

enum dcsu_error_t dcsu_init(struct dcsu_dev_t *dev, uint8_t *rx_buf,
                            size_t rx_buf_len, dcsu_commit_write_handler_t handler);

void dcsu_wait_for_rx_command(struct dcsu_dev_t *dev);

enum dcsu_error_t dcsu_handle_rx_command(struct dcsu_dev_t *dev);

enum dcsu_error_t dcsu_respond_to_rx_command(struct dcsu_dev_t *dev,
                                             enum dcsu_rx_command command,
                                             enum dcsu_rx_msg_error_t response);

enum dcsu_error_t dcsu_recieve_data(struct dcsu_dev_t *dev, uint8_t *data,
                                    size_t data_len, size_t *data_size);

enum dcsu_error_t dcsu_send_data(struct dcsu_dev_t *dev, uint8_t *data,
                                 size_t data_size);

enum dcsu_error_t dcsu_write_sw_status(struct dcsu_dev_t *dev, uint32_t status,
                                       uint32_t status_reg_idx);

enum dcsu_error_t dcsu_finish(struct dcsu_dev_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* __DCSU_DRV_H__ */
