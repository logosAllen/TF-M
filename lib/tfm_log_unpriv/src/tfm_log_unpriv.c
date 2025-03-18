/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <assert.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>

#include "tfm_log_unpriv.h"
#include "tfm_hal_sp_logdev.h"

#define LOG_UNPRIV_BUFFER_SIZE (32)

struct tfm_log_unpriv_data {
    uint8_t buf_pos;
    char buf[LOG_UNPRIV_BUFFER_SIZE];
};

static void output_buf(const char *buf, uint32_t buf_len)
{
    tfm_hal_output_sp_log(buf, buf_len);
}

static void flush_buffer(struct tfm_log_unpriv_data *data)
{
    if (data->buf_pos != 0) {
        output_buf(data->buf, data->buf_pos);
        data->buf_pos = 0;
    }
}

static void output_string_to_buf(void *priv, const char *str, uint32_t len)
{
    struct tfm_log_unpriv_data *data = priv;
    uint32_t i;

    if (len > LOG_UNPRIV_BUFFER_SIZE) {
        /*
         * Flush current buffer and directly output string
         * as we cannot fit it in the buffer
         */
        flush_buffer(data);
        output_buf(str, len);
        return;
    } else if ((data->buf_pos + len) > LOG_UNPRIV_BUFFER_SIZE) {
        /* Flush current buffer and re-use */
        flush_buffer(data);
    }

    for (i = 0; i < len; i++) {
        data->buf[data->buf_pos++] = *str++;
    }
}

void tfm_vprintf_unpriv(const char *fmt, va_list args)
{
    struct tfm_log_unpriv_data data;

    data.buf_pos = 0;

    tfm_vprintf(output_string_to_buf, &data, fmt, args);

    flush_buffer(&data);
}

void tfm_log_unpriv(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    tfm_vprintf_unpriv(fmt, args);
    va_end(args);
}
