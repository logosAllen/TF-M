/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdlib.h>
#include <string.h>

#include "uart_cmsdk_drv.h"
#include "Driver_USART_Common.h"
#include "Driver_USART.h"

#include "mock_uart_cmsdk_drv.h"

#include "unity.h"

#define DEFAULT_PERIPHERAL_CLOCK 75000000UL
#define DEFAULT_UART_BAUDRATE 115200UL

extern ARM_DRIVER_USART Driver_USART0;

static uint32_t UART0_CMSDK_DEV_NS_BASE;
static struct uart_cmsdk_dev_cfg_t UART0_CMSDK_DEV_CFG_NS = {
    .base = (uintptr_t) &UART0_CMSDK_DEV_NS_BASE,
    .default_baudrate = DEFAULT_UART_BAUDRATE
};
static struct uart_cmsdk_dev_data_t UART0_CMSDK_DEV_DATA_NS = {
    .state = 0,
    .system_clk = 0,
    .baudrate = 0
};
struct uart_cmsdk_dev_t UART0_CMSDK_DEV_NS = {
    &(UART0_CMSDK_DEV_CFG_NS),
    &(UART0_CMSDK_DEV_DATA_NS)
};

uint32_t PeripheralClock = DEFAULT_PERIPHERAL_CLOCK;

void test_USART_GetVersion(void)
{
    ARM_DRIVER_VERSION driver_version;

    /* Act */
    driver_version = Driver_USART0.GetVersion();

    /* Assert */
    TEST_ASSERT_EQUAL_UINT16(driver_version.api,
            ARM_USART_API_VERSION);
    TEST_ASSERT_EQUAL_UINT16(driver_version.drv,
            ARM_USART_DRV_VERSION);
}

void test_USART_GetCapabilities(void)
{
    ARM_USART_CAPABILITIES driver_capabilities;

    /* Act */
    driver_capabilities = Driver_USART0.GetCapabilities();

    /* Assert */
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.asynchronous, 0x1);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.synchronous_master, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.synchronous_slave, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.single_wire, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.irda, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.smart_card, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.smart_card_clock, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.flow_control_rts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.flow_control_cts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_tx_complete, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_rx_timeout, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.rts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.cts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.dtr, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.dsr, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.dcd, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.ri, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_cts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_dsr, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_dcd, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.event_ri, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_capabilities.reserved, 0x0);
}

void test_USART_Initialize(void)
{
    int32_t err;

    /* Prepare */
    uart_cmsdk_init_IgnoreAndReturn(UART_CMSDK_ERR_NONE);

    /* Act */
    err = Driver_USART0.Initialize(NULL);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_OK);
}

void test_USART_Uninitialize(void)
{
    int32_t err;

    /* Act */
    err = Driver_USART0.Uninitialize();

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_OK);
}

TEST_CASE(ARM_POWER_OFF, ARM_DRIVER_ERROR_UNSUPPORTED)
TEST_CASE(ARM_POWER_LOW, ARM_DRIVER_ERROR_UNSUPPORTED)
TEST_CASE(ARM_POWER_FULL, ARM_DRIVER_OK)
void test_USART_PowerControl(ARM_POWER_STATE state,
                             int32_t expected_err)
{
    int32_t err;

    /* Act */
    err = Driver_USART0.PowerControl(state);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            expected_err);
}

void test_USART_Send_invalid_data_param(void)
{
    int32_t err;
    uint32_t tx_data_size;

    /* Prepare */
    tx_data_size = 32;

    /* Act */
    err = Driver_USART0.Send(NULL, tx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_PARAMETER);
}


void test_USART_Send_invalid_num_param(void)
{
    int32_t err;
    uint32_t tx_data;
    uint32_t tx_data_size;

    /* Prepare */
    tx_data_size = 0;

    /* Act */
    err = Driver_USART0.Send((void*)&tx_data, tx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_PARAMETER);
}

void test_USART_Send_ok(void)
{
    int32_t err;
    uint32_t tx_data;
    uint32_t tx_data_size;

    /* Prepare */
    tx_data_size = 4;
    uart_cmsdk_tx_ready_IgnoreAndReturn(0x1);
    uart_cmsdk_write_IgnoreAndReturn(UART_CMSDK_ERR_NONE);

    /* Act */
    err = Driver_USART0.Send((void*)&tx_data, tx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_OK);
}

void test_USART_Receive_invalid_data_param(void)
{
    int32_t err;
    uint32_t rx_data_size;

    /* Prepare */
    rx_data_size = 32;

    /* Act */
    err = Driver_USART0.Receive(NULL, rx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_PARAMETER);
}

void test_USART_Receive_invalid_num_param(void)
{
    int32_t err;
    uint32_t rx_data;
    uint32_t rx_data_size;

    /* Prepare */
    rx_data_size = 0;

    /* Act */
    err = Driver_USART0.Receive((void*)&rx_data, rx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_PARAMETER);
}

void test_USART_Receive_ok(void)
{
    int32_t err;
    uint32_t rx_data;
    uint32_t rx_data_size;

    /* Prepare */
    rx_data_size = 4;
    uart_cmsdk_rx_ready_IgnoreAndReturn(0x1);
    uart_cmsdk_read_IgnoreAndReturn(UART_CMSDK_ERR_NONE);

    /* Act */
    err = Driver_USART0.Receive((void*)&rx_data, rx_data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_OK);
}

void test_USART_Transfer(void)
{
    int32_t err;
    uint32_t tx_data;
    uint32_t rx_data;
    uint32_t data_size;

    /* Act */
    err = Driver_USART0.Transfer((void*)&tx_data,
                                 (void*)&rx_data,
                                 data_size);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_UNSUPPORTED);
}

void test_GetTxCount(void)
{
    int32_t err;
    uint32_t tx_count;
    uint32_t tx_data;
    uint32_t tx_data_size;

    /* Prepare */
    tx_count = 0;
    tx_data_size = 4;

    uart_cmsdk_init_IgnoreAndReturn(UART_CMSDK_ERR_NONE);
    uart_cmsdk_tx_ready_IgnoreAndReturn(0x1);
    uart_cmsdk_write_IgnoreAndReturn(UART_CMSDK_ERR_NONE);

    /* Act */
    err = Driver_USART0.Initialize(NULL);
    TEST_ASSERT_EQUAL_MESSAGE(err, ARM_DRIVER_OK,
            "Failed to initialize Driver_USART0");

    err = Driver_USART0.Send((void*)&tx_data, tx_data_size);
    TEST_ASSERT_EQUAL_MESSAGE(err, ARM_DRIVER_OK,
            "Failed to send data using Driver_USART0");

    tx_count = Driver_USART0.GetTxCount();

    /* Asset */
    TEST_ASSERT_EQUAL(tx_count,
            tx_data_size);
}

void test_GetRxCount(void)
{
    int32_t err;
    uint32_t rx_count;
    uint32_t rx_data;
    uint32_t rx_data_size;

    /* Prepare */
    rx_count = 0;
    rx_data_size = 4;

    uart_cmsdk_init_IgnoreAndReturn(UART_CMSDK_ERR_NONE);
    uart_cmsdk_tx_ready_IgnoreAndReturn(0x1);
    uart_cmsdk_write_IgnoreAndReturn(UART_CMSDK_ERR_NONE);

    /* Act */
    err = Driver_USART0.Initialize(NULL);
    TEST_ASSERT_EQUAL_MESSAGE(err, ARM_DRIVER_OK,
            "Failed to initialize Driver_USART0");

    err = Driver_USART0.Send((void*)&rx_data, rx_data_size);
    TEST_ASSERT_EQUAL_MESSAGE(err, ARM_DRIVER_OK,
            "Failed to read data using Driver_USART0");

    rx_count = Driver_USART0.GetRxCount();

    /* Asset */
    TEST_ASSERT_EQUAL(rx_count,
            rx_data_size);
}

TEST_CASE(ARM_USART_CONTROL_TX, ARM_DRIVER_ERROR_UNSUPPORTED)
TEST_CASE(ARM_USART_CONTROL_RX, ARM_DRIVER_ERROR_UNSUPPORTED)
TEST_CASE(ARM_USART_DATA_BITS_8, ARM_DRIVER_ERROR_UNSUPPORTED)
TEST_CASE(ARM_USART_MODE_ASYNCHRONOUS, ARM_DRIVER_OK)
void test_USART_Control(uint32_t control,
                        int32_t expected_err)
{
    int32_t err;

    /* Prepare */
    switch(control & ARM_USART_CONTROL_Msk) {
        case ARM_USART_MODE_ASYNCHRONOUS:
            uart_cmsdk_set_baudrate_IgnoreAndReturn(UART_CMSDK_ERR_NONE);
        break;
    }

    /* Act */
    err = Driver_USART0.Control(control, 0);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            expected_err);
}

void test_USART_GetStatus(void)
{
    ARM_USART_STATUS driver_status;

    /* Act */
    driver_status = Driver_USART0.GetStatus();

    /* Asset */
    TEST_ASSERT_EQUAL_UINT32(driver_status.tx_busy, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.rx_busy, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.tx_underflow, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.rx_overflow, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.rx_break, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.rx_framing_error, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.rx_parity_error, 0x0);
    TEST_ASSERT_EQUAL_UINT32(driver_status.reserved, 0x0);
}

void test_USART_SetModemControl(void)
{
    int32_t err;
    ARM_USART_MODEM_CONTROL modem_control = {0};

    /* Act */
    err = Driver_USART0.SetModemControl(modem_control);

    /* Asset */
    TEST_ASSERT_EQUAL(err,
            ARM_DRIVER_ERROR_UNSUPPORTED);
}

void test_USART_GetModemStatus(void)
{
    ARM_USART_MODEM_STATUS modem_status;

    /* Act */
    modem_status = Driver_USART0.GetModemStatus();

    /* Asset */
    TEST_ASSERT_EQUAL_UINT32(modem_status.cts, 0x0);
    TEST_ASSERT_EQUAL_UINT32(modem_status.dsr, 0x0);
    TEST_ASSERT_EQUAL_UINT32(modem_status.dcd, 0x0);
    TEST_ASSERT_EQUAL_UINT32(modem_status.ri, 0x0);
    TEST_ASSERT_EQUAL_UINT32(modem_status.reserved, 0x0);
}
