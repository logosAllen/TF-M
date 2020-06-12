/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_log.h"

#define MAX_DIGIT_BITS 13

static uint32_t tfm_itoa(int value, unsigned char msg[])
{
    int i = 0;
    uint32_t bits;
    int n = value;

    do {
        i++;  /* get the bits of the HEX number */
    } while ((n /= 16) > 0);

    i += 2;   /* Add the prefix '0x' */
    bits = i;
    msg[i--] = '\0';

    while(i >= 2) {
        if (value % 16 >= 10) {
            msg[i--] = value % 16 - 10 + 'a';
        } else {
            msg[i--] = value % 16 + '0';
        }
        value /= 16;
    }
    msg[0] = '0';
    msg[1] = 'x';
    return bits;
}

int32_t spm_log_msgval(const char *msg, size_t len, uint32_t value)
{
    int32_t result;
    uint32_t bits;
    unsigned char value_str[MAX_DIGIT_BITS];

    bits = tfm_itoa(value, value_str);

    result = tfm_hal_output_spm_log((const char*)msg, len);
    if (result < TFM_HAL_SUCCESS) {
        return result;
    }

    return tfm_hal_output_spm_log((const char*)value_str, bits);
}
