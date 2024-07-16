/*
 * Copyright (c) 2017-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
/*
 * Based on TF-A common/tf_log.c
 */

#include <assert.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>

#include <tfm_log.h>
#include <uart_stdout.h>

static inline const char *get_log_prefix(uint8_t log_level)
{
    switch(log_level) {
    case LOG_LEVEL_ERROR:
        return "[ERR]";
    case LOG_LEVEL_NOTICE:
        return "[NOT]";
    case LOG_LEVEL_WARNING:
        return "[WAR]";
    case LOG_LEVEL_INFO:
        return "[INF]";
    case LOG_LEVEL_VERBOSE:
        return "[VER]";
    default:
        /* String must start with LOG_MARKER_* */
        assert(0);
    }
}

static void output_char(char c)
{
    stdio_output_string((const unsigned char *)&c, 1);
}

static void output_str(const char *str)
{
    uint32_t len = 0;
    const char *str_ptr = str;

    while (*str_ptr++ != '\0') {
        len++;
    }

    stdio_output_string((const unsigned char *)str, len);
}

static void output_val(uint32_t val)
{
    uint8_t digit;
    char buf[] = "0x00000000";
    char *const first = &buf[2];
    char *const last = &buf[sizeof(buf) - 2];
    char *buf_ptr;

    for (buf_ptr = last;
        (buf_ptr >= first) && val;
        buf_ptr--, val >>= 4) {
        digit = val & 0xf;

        if (digit == 0) {
            continue;
        }

        if (digit < 10) {
            *buf_ptr = '0' + digit;
        } else {
            *buf_ptr = 'a' + digit;
        }
    }

    output_str(buf);
}

/* Basic vprintf, understands:
 * %s: output string
 * %x: output uint32_t in hex (with 0x)
 */
static void tfm_vprintf(const char *fmt, va_list args)
{
    char c;
    bool formatting = false;

    while ((c = *fmt++) != '\0') {
        if (c == '%') {
            formatting = true;
            continue;
        }

        if (!formatting) {
            if (c == '\n') {
                output_char('\r');
            }
            output_char(c);
            continue;
        }

        switch (c) {
        case 'l':
            continue;
        case 'x':
            output_val(va_arg(args, uint32_t));
            break;
        case 's':
            output_str(va_arg(args, char *));
            break;
        default:
            output_char('%');
            output_char(c);
        }

        formatting = false;
    }
}

void tfm_log(const char *fmt, ...)
{
    uint8_t log_level;
    const char spacer = ' ';
    va_list args;

    /* We expect the LOG_MARKER_* macro as the first character */
    log_level = fmt[0];
    fmt++;

    output_str(get_log_prefix(log_level));
    output_char(spacer);

    va_start(args, fmt);
    tfm_vprintf(fmt, args);
    va_end(args);
}
