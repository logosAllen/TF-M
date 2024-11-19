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

/* TODO: Move to CMake */
#if 1
#define BUILD_WITH_PL011
#endif

struct uart_dev_s;

typedef enum uart_type_s {
#ifdef BUILD_WITH_PL011
    UART_TYPE_PL011,
#endif
#ifdef BUILD_WITH_CMSDK
    UART_TYPE_CMSDK,
#endif
} uart_type_t;

struct uart_data_s {
    uart_control_t current_control;
};

struct uart_dev_s {
    uart_type_t type;
    void *const drv_data;
    struct uart_data_s data;
};

int32_t _uart_initialize(struct uart_dev_s *dev, uint32_t uart_clk);
void _uart_uninitialize(struct uart_dev_s *dev);

int32_t _uart_set_baudrate(struct uart_dev_s *dev, uint32_t baudrate);
uint32_t _uart_get_baudrate(struct uart_dev_s *dev);

bool _uart_is_readable(struct uart_dev_s *dev);
int32_t _uart_read(struct uart_dev_s *dev, uint8_t *byte);

bool _uart_is_writeable(struct uart_dev_s *dev);
int32_t _uart_write(struct uart_dev_s *dev, uint8_t byte);

void _uart_enable_tx(struct uart_dev_s *dev);
void _uart_disable_tx(struct uart_dev_s *dev);

void _uart_enable_rx(struct uart_dev_s *dev);
void _uart_disable_rx(struct uart_dev_s *dev);

#endif /* __UART_INTERNAL_H__ */
