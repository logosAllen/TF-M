/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DCSU_HAL_H__
#define __DCSU_HAL_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum dcsu_rx_hal_error_t {
    DCSU_RX_HAL_ERROR_SUCCESS = 0x1,
    DCSU_RX_HAL_ERROR_OTP_ALREADY_WRITTEN = 0x2,
    DCSU_RX_HAL_ERROR_OTP_WRITE_FAILED = 0x3,
    DCSU_RX_HAL_ERROR_SOC_UID_NOT_GENERATED = 0x4,
    DCSU_RX_HAL_ERROR_INVALID_NUM_WORDS = 0x5,
    DCSU_RX_HAL_ERROR_OFFSET_TOO_LARGE = 0x6,
    DCSU_RX_HAL_ERROR_OFFSET_INVALID = 0x7,

    DCSU_RX_HAL_ERROR_BUFFER_NOT_SET_UP = 0xF0,
    DCSU_RX_HAL_ERROR_COMMIT_HANDLER_NOT_SET_UP = 0xF1,
    DCSU_RX_HAL_ERROR_INVALID_COMMAND = 0xFF,
    _DCSU_RX_HAL_ERROR_MAX,
};

enum dcsu_tx_hal_error_t {
    DCSU_TX_HAL_ERROR_SUCCESS = 0x1,
    DCSU_TX_HAL_ERROR_GENERIC_FAILURE = 0x2,
    _DCSU_TX_HAL_ERROR_MAX,
};

enum dcsu_rx_hal_error_t dcsu_hal_generate_soc_unique_id(void);
enum dcsu_rx_hal_error_t dcsu_hal_write_soc_area(uint32_t soc_area_offset, uint32_t *data,
                                              size_t data_size);
enum dcsu_rx_hal_error_t dcsu_hal_compute_integrity_check_soc_area(void);

#ifdef __cplusplus
}
#endif

#endif /* __DCSU_HAL_H__ */
