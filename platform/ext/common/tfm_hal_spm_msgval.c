/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_log.h"

#define MAX_BUFFER  1000
#define MAX_DIGIT_BITS 11

void tfm_itoa(int len, unsigned char msg[])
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

char* tfm_strcat(char *msg, const char *value_str)
{
    char *ret = msg;

    while (*msg++ != '\0');
    --msg;
    while ((*msg++ = *value_str++) != '\0');

    return ret;
}

int32_t spm_log_msgval(const char *msg, size_t len, uint32_t value)
{
    int i = 0;
    char ret[MAX_BUFFER];
    unsigned char value_str[MAX_DIGIT_BITS];

    tfm_itoa(value, value_str);

    /* combine the msg with the value */
    tfm_strcat(ret, msg);
    tfm_strcat(ret, (const char*)value_str);

    while (value_str[i++] != '\0') {
        len++;
    }

    return tfm_hal_output_spm_log((const char*)ret, len);
}
