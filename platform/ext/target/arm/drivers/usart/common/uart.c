/*
 * Copyright (c) 2024 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <stdio.h>

#include "uart_internal.h"
#include "Driver_Common.h"

int32_t uart_initialize(struct uart_dev_s *dev, uint32_t uart_clk)
{
    return _uart_initialize(dev->drv_data, uart_clk);
}

void uart_uninitialize(struct uart_dev_s *dev)
{
    _uart_uninitialize(dev->drv_data);
}

int32_t uart_send_bytes(struct uart_dev_s *dev, const uint8_t *data,
    size_t num_bytes)
{
    size_t bytes_sent = 0;

    while (bytes_sent < num_bytes) {
        /* Waits until UART is ready to transmit */
        while (!_uart_is_writeable(dev->drv_data)) {}

        /* As UART is ready to transmit at this point, the write function can
         * not return any transmit error */
        _uart_write(dev->drv_data, *data);

        data++;
        bytes_sent++;
    }

    /* Waits until  transmited */
    while (!_uart_is_writeable(dev->drv_data)) {};

    return ARM_DRIVER_OK;
}

int32_t uart_receive_bytes(struct uart_dev_s *dev, uint8_t *data,
    size_t num_bytes)
{
    size_t bytes_recv = 0;

    while (bytes_recv < num_bytes) {
        /* Waits until one character is received */
        while (!_uart_is_readable(dev)) {}

        /* As UART has received one byte, the read can not
         * return any receive error at this point */
        _uart_read(dev, data);

        data++;
        bytes_recv++;
    }

    return ARM_DRIVER_OK;
}

static void set_rx_tx_enable_disable(struct uart_dev_s *dev, bool is_rx, bool enable)
{
    if (is_rx) {
        if (enable) {
            _uart_enable_rx(dev);
        } else {
            _uart_disable_rx(dev);
        }
    } else {
        if (enable) {
            _uart_enable_tx(dev);
        } else {
            _uart_disable_tx(dev);
        }
    }
}

int32_t uart_set_control(struct uart_dev_s *dev, const uart_control_t *control)
{
    if (!control->asynchronous && (control->baudrate != 0)) {
        return ARM_DRIVER_ERROR_UNSUPPORTED;
    }

    if (control->data_bit || control->parity_bit || control->stop_bit) {
        /* Currently not supported by driver */
        return ARM_DRIVER_ERROR_UNSUPPORTED;
    }

    set_rx_tx_enable_disable(dev, true, control->rx_enabled);
    set_rx_tx_enable_disable(dev, false, control->tx_enabled);

    _uart_set_baudrate(dev, control->baudrate);

    dev->data.current_control = *control;

    return ARM_DRIVER_OK;
}

int32_t uart_get_control(struct uart_dev_s *dev, uart_control_t *control)
{
    uart_control_t *cur_control = &dev->data.current_control;

    cur_control->baudrate = _uart_get_baudrate(dev);

    *control = *cur_control;

    return ARM_DRIVER_OK;
}
