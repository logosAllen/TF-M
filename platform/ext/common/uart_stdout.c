/*
 * Copyright (c) 2017-2019 ARM Limited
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

#include "uart_stdout.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "Driver_USART.h"
#include "target_cfg.h"

/* The USART_STDIO_DRIVER define must be aliased in the platform
 * configuration to the Driver_USARTx object to be used for
 * stdio retargeting
 */
extern ARM_DRIVER_USART USART_STDIO_DRIVER;

static int uart_send_string(const unsigned char *str, int len)
{
    int32_t ret = ARM_DRIVER_OK;

    /* Send to UART */
    ret = USART_STDIO_DRIVER.Send(str, len);
    assert(ret == ARM_DRIVER_OK);

    /* Add a busy wait as the UART is not used in interrupt based mode */
    while (USART_STDIO_DRIVER.GetStatus().tx_busy);

    return len;
}

/* Redirects printf to USART_STDIO_DRIVER in case of ARMCLANG*/
/* __ARMCC_VERSION is only defined starting from Arm compiler version 6 */
#if defined(__ARMCC_VERSION)
#include "rt_sys.h"
FILEHANDLE _sys_open(const char *name, int openmode)
{
    /* Uses the same handle which means same output device */
    return 1;
}

int _sys_close(FILEHANDLE fh)
{
    /* Always successful */
    return 0;
}

int _sys_write(FILEHANDLE fh, const unsigned char *buf,
               unsigned len, int mode)
{
    (void)fh;
    (void)mode;

    (void)uart_send_string(buf, len);

    /* Returns success */
    return 0;
}

int _sys_read(FILEHANDLE fh, unsigned char *buf,
              unsigned len, int mode)
{
    /* Read is not supported */
    return -1;
}

int _sys_istty(FILEHANDLE fh)
{
    /* Buffered output */
    return 0;
}

int _sys_seek(FILEHANDLE fh, long pos)
{
    /* Seek is not supported */
    return -1;
}

long _sys_flen(FILEHANDLE fh)
{
    /* File length is not supported */
    return -1;
}
#elif defined(__GNUC__)
/* Redirects printf to USART_STDIO_DRIVER in case of GNUARM */
int _write(int fd, char *str, int len)
{
    (void)fd;

    return uart_send_string((const unsigned char *)str, len);
}

int _read(int fd, char *str, int len)
{
    (void)fd;
    (void)str;
    (void)len;

    /* Read is not supported */
    return -1;
}
#elif defined(__ICCARM__)
int putchar(int ch)
{
    /* Send byte to USART */
    (void)uart_send_string((const unsigned char *)&ch, 1);

    /* Return character written */
    return ch;
}
#endif

#if defined(__ARMCC_VERSION) || defined(__GNUC__)
void _ttywrch(int ch)
{
    (void)uart_send_string((const unsigned char *)&ch, 1);
}
#endif

void stdio_init(void)
{
    int32_t ret = ARM_DRIVER_OK;
    ret = USART_STDIO_DRIVER.Initialize(NULL);
    assert(ret == ARM_DRIVER_OK);

    ret = USART_STDIO_DRIVER.PowerControl(ARM_POWER_FULL);
    assert(ret == ARM_DRIVER_OK);

    ret = USART_STDIO_DRIVER.Control(ARM_USART_MODE_ASYNCHRONOUS, 115200);
    assert(ret == ARM_DRIVER_OK);
}

void stdio_uninit(void)
{
    int32_t ret = ARM_DRIVER_OK;
    ret = USART_STDIO_DRIVER.Uninitialize();
    assert(ret == ARM_DRIVER_OK);
}
