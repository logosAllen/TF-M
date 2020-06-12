/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_log.h"

#define MAX_DIGIT_BITS 11

static void tfm_itoa(int len, unsigned char msg[])
{
    int i = 0;
    int n = len;

    do {
        i++;  /* get the bits of the digit number */
    } while ((n /= 10) > 0);

    msg[i--] = '\0';

    while(i >= 0) {
        msg[i--] = len % 10 + '0';
        len /= 10;
    }
}

int32_t spm_log_msgval(const char *msg, size_t len, uint32_t value)
{
    int32_t result;
    unsigned char value_str[MAX_DIGIT_BITS];

    tfm_itoa(value, value_str);

    result = tfm_hal_output_spm_log((const char*)msg, len);
    if (result < TFM_HAL_SUCCESS) {
        return result;
    }

    return tfm_hal_output_spm_log((const char*)value_str, sizeof(value_str));
}
