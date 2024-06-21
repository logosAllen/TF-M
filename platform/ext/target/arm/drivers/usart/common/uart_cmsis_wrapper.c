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

#include <string.h>

#include "Driver_USART_Common.h"
#include "uart.h"

#include "host_cmsis_driver_config.h"

typedef struct UARTx_Resources_s {
    struct uart_dev_s *uart_dev;
    uint32_t tx_nbr_bytes;
    uint32_t rx_nbr_bytes;
    ARM_USART_SignalEvent_t cb_event;
} UARTx_Resources;

extern uint32_t PeripheralClock;

static ARM_DRIVER_VERSION ARM_USARTx_GetVersion(UARTx_Resources *uart_dev)
{
    static ARM_DRIVER_VERSION usuart_version;
    uart_version_t *version = uart_get_version(uart_dev->uart_dev);

    /* Currently just assume the structures are the same */
    _Static_assert(sizeof(uart_version_t) == sizeof(ARM_DRIVER_VERSION));
    memcpy(&usuart_version, version, sizeof(uart_capabilities_t));

    return usuart_version;
}

static ARM_USART_CAPABILITIES ARM_USARTx_GetCapabilities(UARTx_Resources *uart_dev)
{
    static ARM_USART_CAPABILITIES usuart_capabilites;
    uart_capabilities_t *capabilites = uart_get_capabilities(uart_dev->uart_dev);
    
    /* Currently just assume the structures are the same */
    _Static_assert(sizeof(uart_capabilities_t) == sizeof(ARM_USART_CAPABILITIES));
    memcpy(&usuart_capabilites, capabilites, sizeof(uart_capabilities_t));

    return usuart_capabilites;
}

static int32_t ARM_USARTx_Initialize(UARTx_Resources* uart_dev, ARM_USART_SignalEvent_t cb_event)
{
    int32_t err;

    /* Initializes and enabled generic uart driver */
    err = uart_initialize(uart_dev->uart_dev, PeripheralClock);
    if (err != ARM_DRIVER_OK) {
        return err;
    }

    uart_dev->cb_event = cb_event;

    return ARM_DRIVER_OK;
}

static int32_t ARM_USARTx_Uninitialize(UARTx_Resources* uart_dev)
{
    /* Disables and uninitializes generic UART driver */
    uart_uninitialize(uart_dev->uart_dev);

    return ARM_DRIVER_OK;
}

static int32_t ARM_USARTx_PowerControl(UARTx_Resources* uart_dev,
                                              ARM_POWER_STATE state)
{
    ARG_UNUSED(uart_dev);

    switch (state) {
    case ARM_POWER_OFF:
    case ARM_POWER_LOW:
        return ARM_DRIVER_ERROR_UNSUPPORTED;
    case ARM_POWER_FULL:
    /* Nothing to be done */
        return ARM_DRIVER_OK;
    default:
        return ARM_DRIVER_ERROR_PARAMETER;
    }
}

static int32_t ARM_USARTx_Send(UARTx_Resources* uart_dev, const void *data,
                                      uint32_t num)
{
    const uint8_t* p_data = (const uint8_t *)data;
    int32_t err;

    if ((data == NULL) || (num == 0U)) {
        /* Invalid parameters */
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    /* Resets previous TX counter */
    uart_dev->tx_nbr_bytes = 0;

    err = uart_send_bytes(uart_dev->uart_dev, p_data, num);
    if (err != ARM_DRIVER_OK) {
        return err;
    }

    /* All bytes transmitted */
    uart_dev->tx_nbr_bytes += num;

    if (uart_dev->cb_event != NULL) {
        uart_dev->cb_event(ARM_USART_EVENT_SEND_COMPLETE);
    }

    return ARM_DRIVER_OK;
}

static int32_t ARM_USARTx_Receive(UARTx_Resources* uart_dev,
                                         void *data, uint32_t num)
{
    uint8_t *p_data = (uint8_t *)data;
    int32_t err;

    if ((data == NULL) || (num == 0U)) {
        /* Invalid parameters */
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    /* Resets previous RX counter */
    uart_dev->rx_nbr_bytes = 0;

    err = uart_receive_bytes(uart_dev->uart_dev, p_data, num);
    if (err != ARM_DRIVER_OK) {
        return err;
    }

    /* All bytes recieved */
    uart_dev->rx_nbr_bytes += num;

    if (uart_dev->cb_event != NULL) {
        uart_dev->cb_event(ARM_USART_EVENT_RECEIVE_COMPLETE);
    }

    return ARM_DRIVER_OK;
}

static uint32_t ARM_USARTx_GetTxCount(UARTx_Resources* uart_dev)
{
    return uart_dev->tx_nbr_bytes;
}

static uint32_t ARM_USARTx_GetRxCount(UARTx_Resources* uart_dev)
{
    return uart_dev->rx_nbr_bytes;
}

static int32_t ARM_USARTx_Control(UARTx_Resources* uart_dev, uint32_t control,
                                         uint32_t arg)
{
    int32_t err;
    uart_control_t control_vals;

    err = uart_get_control(uart_dev->uart_dev, &control_vals);
    if (err != ARM_DRIVER_OK) {
        return err;
    }

    switch (control & ARM_USART_CONTROL_Msk) {
#ifdef UART_TX_RX_CONTROL_ENABLED
        case ARM_USART_CONTROL_TX:
            if (arg == 0) {
                control_vals.tx_enable = 0;
            } else if (arg == 1) {
                control_vals.tx_enable = 1;
            } else {
                return ARM_DRIVER_ERROR_PARAMETER;
            }
            break;
        case ARM_USART_CONTROL_RX:
            if (arg == 0) {
                control_vals.rx_enable = 0;
            } else if (arg == 1) {
                control_vals.rx_enable = 1
            } else {
                return ARM_DRIVER_ERROR_PARAMETER;
            }
            break;
#endif
        case ARM_USART_MODE_ASYNCHRONOUS:
            control_vals.baudrate = arg;
            break;
        /* Unsupported command */
        default:
            return ARM_DRIVER_ERROR_UNSUPPORTED;
    }

    control_vals.data_bit = control & ARM_USART_DATA_BITS_Msk;
    control_vals.parity_bit = control & ARM_USART_PARITY_Msk;
    control_vals.stop_bit = control & ARM_USART_STOP_BITS_Msk;

    err = uart_set_control(uart_dev->uart_dev, &control_vals);
    if (err != ARM_DRIVER_OK) {
        return err;
    }

    return ARM_DRIVER_OK;
}

static ARM_USART_STATUS ARM_USARTx_GetStatus(void)
{
    ARM_USART_STATUS status = {0, 0, 0, 0, 0, 0, 0, 0};
    return status;
}

static int32_t ARM_USARTx_SetModemControl(ARM_USART_MODEM_CONTROL control)
{
    ARG_UNUSED(control);
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static ARM_USART_MODEM_STATUS ARM_USARTx_GetModemStatus(void)
{
    ARM_USART_MODEM_STATUS modem_status = {0, 0, 0, 0, 0};
    return modem_status;
}

#define CMSIS_DRIVER_DEFINE(USART_DEV, USART_DRIVER_NAME)                     \
static UARTx_Resources USART_DRIVER_NAME##_DEV = {                            \
    .uart_dev = &USART_DEV,                                                   \
};                                                                            \
                                                                              \
 \
static ARM_DRIVER_VERSION USART_DRIVER_NAME##_GetVersion(void) \
{ \
    return ARM_USARTx_GetVersion(&USART_DRIVER_NAME##_DEV); \
} \
                                                                            \
static ARM_USART_CAPABILITIES USART_DRIVER_NAME##_GetCapabilites(void) \
{ \
    return ARM_USARTx_GetCapabilities(&USART_DRIVER_NAME##_DEV); \
} \
                                                                              \
static int32_t USART_DRIVER_NAME##_Initialize(                                \
                                        ARM_USART_SignalEvent_t cb_event)     \
{                                                                             \
    USART_DRIVER_NAME##_DEV.cb_event = cb_event;                              \
                                                                              \
    return ARM_USARTx_Initialize(&USART_DRIVER_NAME##_DEV, cb_event);         \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_Uninitialize(void)                         \
{                                                                             \
    return ARM_USARTx_Uninitialize(&USART_DRIVER_NAME##_DEV);                 \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_PowerControl(ARM_POWER_STATE state)        \
{                                                                             \
    return ARM_USARTx_PowerControl(&USART_DRIVER_NAME##_DEV, state);          \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_Send(const void *data, uint32_t num)       \
{                                                                             \
    return ARM_USARTx_Send(&USART_DRIVER_NAME##_DEV, data, num);              \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_Receive(void *data, uint32_t num)          \
{                                                                             \
    return ARM_USARTx_Receive(&USART_DRIVER_NAME##_DEV, data, num);           \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_Transfer(const void *data_out,             \
                                            void *data_in,                    \
                                            uint32_t num)                     \
{                                                                             \
    ARG_UNUSED(data_out);                                                     \
    ARG_UNUSED(data_in);                                                      \
    ARG_UNUSED(num);                                                          \
                                                                              \
    return ARM_DRIVER_ERROR_UNSUPPORTED;                                      \
}                                                                             \
                                                                              \
static uint32_t USART_DRIVER_NAME##_GetTxCount(void)                          \
{                                                                             \
    return ARM_USARTx_GetTxCount(&USART_DRIVER_NAME##_DEV);                   \
}                                                                             \
                                                                              \
static uint32_t USART_DRIVER_NAME##_GetRxCount(void)                          \
{                                                                             \
    return ARM_USARTx_GetRxCount(&USART_DRIVER_NAME##_DEV);                   \
}                                                                             \
static int32_t USART_DRIVER_NAME##_Control(uint32_t control, uint32_t arg)    \
{                                                                             \
    return ARM_USARTx_Control(&USART_DRIVER_NAME##_DEV, control, arg);        \
}                                                                             \
                                                                              \
static ARM_USART_STATUS USART_DRIVER_NAME##_GetStatus(void)                   \
{                                                                             \
    return ARM_USARTx_GetStatus();                                            \
}                                                                             \
                                                                              \
static int32_t USART_DRIVER_NAME##_SetModemControl(                           \
                                             ARM_USART_MODEM_CONTROL control) \
{                                                                             \
    return ARM_USARTx_SetModemControl(control);                               \
}                                                                             \
                                                                              \
static ARM_USART_MODEM_STATUS USART_DRIVER_NAME##_GetModemStatus(void)        \
{                                                                             \
    return ARM_USARTx_GetModemStatus();                                       \
}                                                                             \
                                                                              \
ARM_DRIVER_USART USART_DRIVER_NAME   = {                                      \
    USART_DRIVER_NAME##_GetVersion,                                           \
    USART_DRIVER_NAME##_GetCapabilites,                                       \
    USART_DRIVER_NAME##_Initialize,                                           \
    USART_DRIVER_NAME##_Uninitialize,                                         \
    USART_DRIVER_NAME##_PowerControl,                                         \
    USART_DRIVER_NAME##_Send,                                                 \
    USART_DRIVER_NAME##_Receive,                                              \
    USART_DRIVER_NAME##_Transfer,                                             \
    USART_DRIVER_NAME##_GetTxCount,                                           \
    USART_DRIVER_NAME##_GetRxCount,                                           \
    USART_DRIVER_NAME##_Control,                                              \
    USART_DRIVER_NAME##_GetStatus,                                            \
    USART_DRIVER_NAME##_SetModemControl,                                      \
    USART_DRIVER_NAME##_GetModemStatus                                        \
}

FOR_EACH_UART_DEVICE(CMSIS_DRIVER_DEFINE);
