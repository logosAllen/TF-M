/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "uart_stdout.h"
#include "tfm_hal_spm_logdev.h"

int32_t tfm_hal_output_spm_log(const char *str, uint32_t len)
{
    /* Peripheral based log function call the stdio_output_string directly */
    return stdio_output_string((const unsigned char*)str, len);
}
