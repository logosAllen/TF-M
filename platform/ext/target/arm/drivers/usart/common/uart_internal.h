/*
 * Copyright (c) 2024 Arm Limited
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __UART_INTERNAL_H__
#define __UART_INTERNAL_H__

#include <stdint.h>
#include <stdbool.h>

#include "uart.h"

struct uart_dev_s;

struct uart_funcs_s {
    uart_version_t *(*get_version)(struct uart_dev_s *dev);
    uart_capabilities_t *(*get_capabilites)(struct uart_dev_s *dev);

    int32_t (*init)(struct uart_dev_s *dev, uint32_t uart_clk);
    void (*uninit)(struct uart_dev_s *dev);

    int32_t (*set_baudrate)(struct uart_dev_s *dev, uint32_t baudrate);
    uint32_t (*get_baudrate)(struct uart_dev_s *dev);

    bool (*is_readable)(struct uart_dev_s *dev);
    int32_t (*read)(struct uart_dev_s *dev, uint8_t *byte);

    bool (*is_writeable)(struct uart_dev_s *dev);
    int32_t (*write)(struct uart_dev_s *dev, uint8_t byte);

    void (*enable_tx)(struct uart_dev_s *dev);
    void (*disable_tx)(struct uart_dev_s *dev);

    void (*enable_rx)(struct uart_dev_s *dev);
    void (*disable_rx)(struct uart_dev_s *dev);
};

struct uart_data_s {
    uart_control_t current_control;
};

struct uart_dev_s {
    void *const drv_data;
    struct uart_data_s data;
    const struct uart_funcs_s *const funcs;
};

#endif /* __UART_INTERNAL_H__ */
