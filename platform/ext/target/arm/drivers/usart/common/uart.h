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

#ifndef __UART__H__
#define __UART__H__

#include <stdint.h>

typedef const struct uart_version_s {
  uint16_t api;
  uint16_t drv;
} uart_version_t;

typedef struct uart_control_s {
  uint32_t tx_enabled         : 1;
  uint32_t rx_enabled         : 1;
  uint32_t asynchronous       : 1;
  uint32_t data_bit           : 1;
  uint32_t parity_bit         : 1;
  uint32_t stop_bit           : 1;
  uint32_t baudrate;
} uart_control_t;

struct uart_dev_s;

int32_t uart_initialize(struct uart_dev_s *dev, uint32_t uart_clk);

void uart_uninitialize(struct uart_dev_s *dev);

int32_t uart_send_bytes(struct uart_dev_s *dev, const uint8_t *data,
    size_t num_bytes);

int32_t uart_receive_bytes(struct uart_dev_s *dev, uint8_t *data,
    size_t num_bytes);

int32_t uart_set_control(struct uart_dev_s *dev, const uart_control_t *control);

int32_t uart_get_control(struct uart_dev_s *dev, uart_control_t *control);

#endif /* __UART_H__ */