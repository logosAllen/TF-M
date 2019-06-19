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
#include "uart_stdout.h"

/* Imports USART driver */
extern ARM_DRIVER_USART TFM_DRIVER_STDIO;
#define UART_PUTC(c) (void)TFM_DRIVER_STDIO.Send(&c, 1);

void tfm_core_log_puts(const char *str)
{
    assert(str != NULL);

    for ( ; *str != '\0'; str++) {
        (void)UART_PUTC(*str);
    }
}

void tfm_core_log_putc(const char ch)
{
    (void)UART_PUTC(ch);
}

void tfm_core_log_put_buf(const char *str, size_t sz)
{
    int i;

    assert(str != NULL);
    assert(sz >= 0);

    for (i = 0; i < sz; i++) {
        if (*str != '\0') {
            (void)UART_PUTC(*str);
            str++;
        } else {
            return;
        }
    }
}

static char HEX_DIGITS[] = "0123456789ABCDEF";

void tfm_core_log_hex(uint32_t num)
{
    char HEX_STR[8];
    uint32_t pos = 0;

    while (pos < 8) {
        HEX_STR[pos++] = HEX_DIGITS[(num & 0xF0000000) >> 28];
        num <<= 4;
    }

    tfm_core_log_put_buf(HEX_STR, sizeof(HEX_STR));
}
