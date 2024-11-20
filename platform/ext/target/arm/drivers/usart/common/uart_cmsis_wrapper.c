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

#include <stddef.h>
#include <assert.h>

#include "uart_internal.h"
#include "Driver_Common.h"
#include "Driver_USART_Common.h"

int32_t _uart_initialize(struct uart_dev_s *dev, uint32_t uart_clk)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    int32_t ret;

    ret = drv_dev->Initialize(NULL);
    if (ret != ARM_DRIVER_OK) {
        return ret;
    }

    ret = drv_dev->PowerControl(ARM_POWER_FULL);
    if (ret != ARM_DRIVER_OK) {
        return ret;
    }

    return 0;
}

void _uart_uninitialize(struct uart_dev_s *dev)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    int32_t ret;

    drv_dev->PowerControl(ARM_POWER_OFF);

    ret = drv_dev->Uninitialize();
    assert(ret = ARM_DRIVER_OK);
    (void)ret;
}

int32_t _uart_set_baudrate(struct uart_dev_s *dev, uint32_t baudrate)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    int32_t ret;

    ret = drv_dev->Control(ARM_USART_MODE_ASYNCHRONOUS,
                           baudrate);
    if (ret != ARM_DRIVER_OK) {
        return ret;
    }
}

uint32_t _uart_get_baudrate(struct uart_dev_s *dev)
{
    return -1; /* Unsupported */
}

bool _uart_is_readable(struct uart_dev_s *dev)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;

    return !drv_dev->GetStatus().rx_busy;
}

int32_t _uart_read(struct uart_dev_s *dev, uint8_t *byte)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    int32_t ret;

    ret = drv_dev->Receive(byte, 1);
    if (ret != ARM_DRIVER_OK) {
        return ret;
    }

    return 0;
}

bool _uart_is_writeable(struct uart_dev_s *dev)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;

    return !drv_dev->GetStatus().tx_busy;
}

int32_t _uart_write(struct uart_dev_s *dev, uint8_t byte)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    int32_t ret;

    ret = drv_dev->Send(&byte, 1);
    if (ret != ARM_DRIVER_OK) {
        return ret;
    }

    return 0;
}

static void control_tx_rx(struct uart_dev_s *dev, bool is_rx,
    bool enable)
{
    ARM_DRIVER_USART *drv_dev = dev->drv_data;
    uint32_t control;

    control = is_rx ?
        ARM_USART_CONTROL_RX : ARM_USART_CONTROL_TX;
    drv_dev->Control(control, enable);
}

void _uart_enable_tx(struct uart_dev_s *dev)
{
    control_tx_rx(dev, false, true);
}

void _uart_disable_tx(struct uart_dev_s *dev)
{
    control_tx_rx(dev, false, false);
}

void _uart_enable_rx(struct uart_dev_s *dev)
{
    control_tx_rx(dev, true, true);
}

void _uart_disable_rx(struct uart_dev_s *dev)
{
    control_tx_rx(dev, true, false);
}
