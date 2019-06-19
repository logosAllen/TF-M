/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <assert.h>
#include <stddef.h>
#include "Driver_USART.h"
#include "target_cfg.h"
#include "tfm_utils.h"
#include "uart_stdout.h"

/* Imports USART driver */
extern ARM_DRIVER_USART TFM_DRIVER_STDIO;
#define UART_PUTC(c)                                \
        do {                                        \
            (void)TFM_DRIVER_STDIO.Send(&c, 1);     \
        } while (0)

void tfm_core_log_puts(const char *str)
{
    TFM_ASSERT(str != NULL);

    while (*str != '\0') {
        UART_PUTC(*str);
        str++;
    }
}

void tfm_core_log_putc(const char ch)
{
    UART_PUTC(ch);
}

void tfm_core_log_put_buf(const char *str, size_t len)
{
    int i;

    TFM_ASSERT(str != NULL);
    TFM_ASSERT(len >= 0);

    for (i = 0; i < len; i++, str++) {
        UART_PUTC(*str);
    }
}

const static char HEX_DIGITS[] = "0123456789ABCDEF";

void tfm_core_log_hex(uint32_t num)
{
    uint32_t pos;

    for (pos = 0; pos < 8; pos++, num <<= 4) {
        UART_PUTC(HEX_DIGITS[(num & 0xF0000000) >> 28]);
    }
}
