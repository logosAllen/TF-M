/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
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

static void output_log(const unsigned char *str, uint32_t len)
{
    tfm_hal_output_sp_log(str, len);
}

void tfm_log_unpriv(const char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    tfm_vprintf(output_log, fmt, args);
    va_end(args);
}
