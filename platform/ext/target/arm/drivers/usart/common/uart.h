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

typedef const struct uart_capabilities_s {
  uint32_t asynchronous       : 1;      ///< supports UART (Asynchronous) mode
  uint32_t synchronous_master : 1;      ///< supports Synchronous Master mode
  uint32_t synchronous_slave  : 1;      ///< supports Synchronous Slave mode
  uint32_t single_wire        : 1;      ///< supports UART Single-wire mode
  uint32_t irda               : 1;      ///< supports UART IrDA mode
  uint32_t smart_card         : 1;      ///< supports UART Smart Card mode
  uint32_t smart_card_clock   : 1;      ///< Smart Card Clock generator available
  uint32_t flow_control_rts   : 1;      ///< RTS Flow Control available
  uint32_t flow_control_cts   : 1;      ///< CTS Flow Control available
  uint32_t event_tx_complete  : 1;      ///< Transmit completed event: \ref ARM_USART_EVENT_TX_COMPLETE
  uint32_t event_rx_timeout   : 1;      ///< Signal receive character timeout event: \ref ARM_USART_EVENT_RX_TIMEOUT
  uint32_t rts                : 1;      ///< RTS Line: 0=not available, 1=available
  uint32_t cts                : 1;      ///< CTS Line: 0=not available, 1=available
  uint32_t dtr                : 1;      ///< DTR Line: 0=not available, 1=available
  uint32_t dsr                : 1;      ///< DSR Line: 0=not available, 1=available
  uint32_t dcd                : 1;      ///< DCD Line: 0=not available, 1=available
  uint32_t ri                 : 1;      ///< RI Line: 0=not available, 1=available
  uint32_t event_cts          : 1;      ///< Signal CTS change event: \ref ARM_USART_EVENT_CTS
  uint32_t event_dsr          : 1;      ///< Signal DSR change event: \ref ARM_USART_EVENT_DSR
  uint32_t event_dcd          : 1;      ///< Signal DCD change event: \ref ARM_USART_EVENT_DCD
  uint32_t event_ri           : 1;      ///< Signal RI change event: \ref ARM_USART_EVENT_RI
} uart_capabilities_t;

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

uart_version_t *uart_get_version(struct uart_dev_s *dev);

uart_capabilities_t *uart_get_capabilities(struct uart_dev_s *dev);

int32_t uart_initialize(struct uart_dev_s *dev, uint32_t uart_clk);

void uart_uninitialize(struct uart_dev_s *dev);

int32_t uart_send_bytes(struct uart_dev_s *dev, const uint8_t *data,
    size_t num_bytes);

int32_t uart_receive_bytes(struct uart_dev_s *dev, uint8_t *data,
    size_t num_bytes);

int32_t uart_set_control(struct uart_dev_s *dev, const uart_control_t *control);

int32_t uart_get_control(struct uart_dev_s *dev, uart_control_t *control);

#endif /* __UART_H__ */