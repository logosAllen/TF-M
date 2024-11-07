/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "dcsu_drv.h"

#include "dcsu_reg_defs.h"
#include "dcsu_hal.h"
#include "fatal_error.h"

#include <assert.h>

static enum dcsu_error_t rx_hal_err_to_dcsu_err(enum dcsu_rx_hal_error_t hal_err)
{
    return hal_err == DCSU_RX_HAL_ERROR_SUCCESS ? DCSU_ERROR_NONE : DCSU_ERROR_RX_HAL_BASE + hal_err;
}

static enum dcsu_error_t dcsu_rx_return_value(struct dcsu_dev_t *dev, enum dcsu_rx_hal_error_t hal_err)
{
    struct _dcsu_reg_map_t* p_dcsu = (struct _dcsu_reg_map_t*)dev->cfg->base;

    assert(hal_err != 0);
    p_dcsu->diag_rx_command = (hal_err & 0xFF) << 24;

    return hal_err_to_dcsu_err(hal_err);
}

static enum dcsu_error_t dcsu_rx_generate_soc_unique_id(struct dcsu_dev_t *dev)
{
    enum dcsu_rx_hal_error_t hal_err;

    hal_err = dcsu_hal_generate_soc_unique_id();

    return dcsu_rx_return_value(dev, hal_err);
}

static enum dcsu_error_t dcsu_rx_write_soc_area(struct dcsu_dev_t *dev)
{
    struct _dcsu_reg_map_t* p_dcsu = (struct _dcsu_reg_map_t*)dev->cfg->base;
    enum dcsu_rx_hal_error_t hal_err;
    uint32_t write_num_words = ((p_dcsu->diag_rx_command >> 8) & 0b11) + 1;

    hal_err = dcsu_hal_write_soc_area(p_dcsu->diag_rx_large_param,
                                      (uint32_t *)p_dcsu->diag_rx_data,
                                      write_num_words * sizeof(uint32_t));

    return dcsu_rx_return_value(dev, hal_err);
}

static enum dcsu_error_t dcsu_rx_compute_integrity_check_soc_area(struct dcsu_dev_t *dev)
{
    enum dcsu_rx_hal_error_t hal_err;

    hal_err = dcsu_hal_compute_integrity_check_soc_area();

    return dcsu_rx_return_value(dev, hal_err);
}

static enum dcsu_error_t dcsu_rx_write(struct dcsu_dev_t *dev)
{
    struct _dcsu_reg_map_t* p_dcsu = (struct _dcsu_reg_map_t*)dev->cfg->base;
    uint32_t write_num_words = ((p_dcsu->diag_rx_command >> 8) & 0b11) + 1;
    uint32_t rx_buf_offset = p_dcsu->diag_rx_large_param;
    enum dcsu_rx_hal_error_t hal_err;

    if (dev->rx_buf_len == 0) {
        hal_err = DCSU_RX_HAL_ERROR_BUFFER_NOT_SET_UP;
        goto out;
    }

    if (rx_buf_offset + write_num_words * sizeof(uint32_t) >= dev->rx_buf_len) {
        hal_err = DCSU_RX_HAL_ERROR_OFFSET_TOO_LARGE;
        goto out;
    }

    for (uint32_t idx = 0; idx < write_num_words; idx++) {
        dev->rx_buf[rx_buf_offset + idx] = p_dcsu->diag_rx_data[idx];
    }

    hal_err = DCSU_RX_HAL_ERROR_SUCCESS;

out:
    return dcsu_rx_return_value(dev, hal_err);

}

static enum dcsu_error_t dcsu_rx_commit_write(struct dcsu_dev_t *dev)
{
    enum dcsu_rx_hal_error_t hal_err;

    if (dev->handler == NULL) {
        hal_err = DCSU_RX_HAL_ERROR_COMMIT_HANDLER_NOT_SET_UP;
        goto out;
    }

    hal_err = dev->handler(dev->rx_buf, dev->rx_buf_len);

out:
    return dcsu_rx_return_value(dev, hal_err);
}

enum dcsu_error_t dcsu_handle_rx_command(struct dcsu_dev_t *dev)
{
    struct _dcsu_reg_map_t* p_dcsu = (struct _dcsu_reg_map_t*)dev->cfg->base;

    switch(p_dcsu->diag_rx_command & 0xFF) {
    case DCSU_RX_COMMAND_GENERATE_SOC_UNIQUE_ID:
        return dcsu_rx_generate_soc_unique_id(dev);
    case DCSU_RX_COMMAND_WRITE_SOC_AREA:
        return dcsu_rx_write_soc_area(dev);
    case DCSU_RX_COMMAND_COMPUTE_INTEGRITY_CHECK_SOC_AREA:
        return dcsu_rx_compute_integrity_check_soc_area(dev);
    case DCSU_RX_COMMAND_WRITE_DATA:
        return dcsu_rx_write(dev);
    case DCSU_RX_COMMAND_COMMIT_WRITE:
        return dcsu_rx_commit_write(dev);
    case DCSU_RX_COMMAND_NOP:
        return DCSU_ERROR_NO_COMMAND_PENDING;
    default:
        return dcsu_rx_return_value(dev, DCSU_RX_HAL_ERROR_INVALID_COMMAND);
    }
}

static enum dcsu_error_t tx_hal_err_to_dcsu_err(enum dcsu_tx_hal_error_t hal_err)
{
    return hal_err == DCSU_TX_HAL_ERROR_SUCCESS ? DCSU_ERROR_NONE : DCSU_ERROR_TX_HAL_BASE + hal_err;
}

static enum dcsu_error_t dcsu_tx_export_data(struct dcsu_dev_t *dev,
                                             uint32_t *data_buf, size_t data_size)
{
    struct _dcsu_reg_map_t* p_dcsu = (struct _dcsu_reg_map_t*)dev->cfg->base;
    uint32_t tx_command = 0;
    uint32_t data_word_size = data_size / sizeof(uint32_t);
    enum dcsu_tx_hal_error_t hal_err;

    assert(data_word_size > 0);
    assert(data_word_size <= (sizeof(p_dcsu->diag_tx_data) / sizeof(uint32_t)));

    tx_command |= (data_word_size - 1) << 8;
    tx_command |= DCSU_TX_COMMAND_WRITE_DATA & 0xFF;

    for (uint32_t idx = 0; idx < data_size / sizeof(uint32_t); idx++) {
        p_dcsu->diag_tx_data[idx] = data_buf[idx];
    }

    p_dcsu->diag_tx_command = tx_command;

    while ((hal_err = ((p_dcsu->diag_tx_command >> 24) & 0xFF)) == 0) { }

    return tx_hal_err_to_dcsu_err(hal_err);
}


enum dcsu_error_t dcsu_write_data(struct dcsu_dev_t *dev, uint32_t *data_buf, size_t data_size)
{

    for (uint32_t idx = 0; idx < data_size / sizeof(uint32_t); idx++) {
    }
}
