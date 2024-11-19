/*
 * Copyright (c) 2017-2023 ARM Limited
 *
 * Licensed under the Apace License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apace.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "Driver_USART.h"
#include "target_cfg.h"
#include "device_cfg.h"

#include "uart.h"
#include "uart_internal.h"

#if 0
/* Imports USART driver */
#if DOMAIN_NS == 1U
extern ARM_DRIVER_USART NS_DRIVER_STDIO;
#define STDIO_DRIVER    NS_DRIVER_STDIO
#else
extern ARM_DRIVER_USART TFM_DRIVER_STDIO;
#define STDIO_DRIVER    TFM_DRIVER_STDIO
#endif
#endif

static bool is_initialized = false;

/* TODO: Will be defined in platform file */
extern struct uart_pl011_dev_t UART0_LOCAL_PL011_DEV_NS;
static struct uart_dev_s uart_device = {
    .type = UART_TYPE_PL011,
    .drv_data = &UART0_LOCAL_PL011_DEV_NS,
};
extern uint32_t PeripheralClock;     /*!< Peripheral Clock Frequency */

int stdio_output_string(const char *str, uint32_t len)
{
    int32_t ret;

    ret = uart_send_bytes(&uart_device, (const uint8_t *)str, len);
    if (ret != ARM_DRIVER_OK) {
        return 0;
    }

    return len;
}

void stdio_is_initialized_reset(void)
{
    is_initialized = false;
}

bool stdio_is_initialized(void)
{
    return is_initialized;
}

/* Redirects printf to STDIO_DRIVER in case of ARMCLANG*/
#if defined(__ARMCC_VERSION)
/* Struct FILE is implemented in stdio.h. Used to redirect printf to
 * STDIO_DRIVER
 */
FILE __stdout;
FILE __stderr;
/* __ARMCC_VERSION is only defined starting from Arm compiler version 6 */
int fputc(int ch, FILE *f)
{
    (void)f;

    /* Send byte to USART */
    (void)stdio_output_string((const char *)&ch, 1);

    /* Return character written */
    return ch;
}
#elif defined(__GNUC__)
/* Redirects printf to STDIO_DRIVER in case of GNUARM */
int _write(int fd, char *str, int len)
{
    (void)fd;

    /* Send string and return the number of characters written */
    return stdio_output_string(str, (uint32_t)len);
}
#elif defined(__ICCARM__)
int putchar(int ch)
{
    /* Send byte to USART */
    (void)stdio_output_string((const char *)&ch, 1);

    /* Return character written */
    return ch;
}
#endif

void stdio_init(void)
{
    int32_t ret = ARM_DRIVER_ERROR;
    uart_control_t uart_control;

    ret = uart_initialize(&uart_device, PeripheralClock);
    if (ret != ARM_DRIVER_OK) {
        assert(0);
        return;
    }

    uart_control = (uart_control_t) {
        .asynchronous = 1,
        .baudrate = DEFAULT_UART_BAUDRATE,
        .tx_enabled = 1,
    };
    ret = uart_set_control(&uart_device, &uart_control);
    if (ret != ARM_DRIVER_OK) {
        assert(0);
        return;
    }

    is_initialized = true;
}

void stdio_uninit(void)
{
    uart_uninitialize(&uart_device);

    is_initialized = false;
}
