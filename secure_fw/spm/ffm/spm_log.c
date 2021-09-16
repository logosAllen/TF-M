/*
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_log.h"
#if (TFM_SYSTEM_FP >= 1)
#include <stdbool.h>
#include "tfm_core_utils.h"
#endif

#define MAX_DIGIT_BITS 12  /* 8 char for number, 2 for '0x' and 2 for '\r\n' */
#if (TFM_SYSTEM_FP >= 1)
/* 1 for '+/-', 1 for '.' and 2 for '\r\n', remainings are for number */
#define MAX_DIGIT_BITS_F      (24)
#define MAX_DECIMAL_BITS      (6) /* Upto 6 decimal points */
#define MAX_DECIMAL_NUM       (1000000U)
#define MAX_FLOAT_NUM         (1e9)

#define ERROR_NAN             ("nan\r\n")
#define ERROR_NOT_SUPPORTED   ("not support\r\n")
#endif

const static char HEX_TABLE[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                                 '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};

/**
 * \brief Convert digit number into HEX format string, the string have '0x'
 *        prefix and leading zeros are not stripped.
 *
 * \param[in]  value  A value need to be converted.
 * \param[in]  msg    A string message that the value converted to.
 *
 */

static void to_hex(uint32_t value, char msg[])
{
    int i = MAX_DIGIT_BITS - 1;

    msg[i--] = '\n';
    msg[i--] = '\r';
    for (; i > 1; i--, value >>= 4) {
        msg[i] = HEX_TABLE[value & 0xF];
    }
    msg[i--] = 'x';
    msg[i--] = '0';
}

int32_t spm_log_msgval(const char *msg, size_t len, uint32_t value)
{
    int32_t result_msg = 0, result_val;
    char value_str[MAX_DIGIT_BITS];

    if (msg && len) {
        result_msg = tfm_hal_output_spm_log(msg, len);
        if (result_msg < TFM_HAL_SUCCESS) {
            return result_msg;
        }
    }

    to_hex(value, value_str);

    result_val = tfm_hal_output_spm_log(value_str,
                                        MAX_DIGIT_BITS);
    if (result_val < TFM_HAL_SUCCESS) {
        return result_val;
    }
    return (result_msg + result_val);
}

#if (TFM_SYSTEM_FP >= 1)
void ftoa(double num, char* num_buff)
{
    int count = 0, k = 0;
    int i = 0, j = 0, temp = 0;
    bool f_neg = false;

    /* NAN detection */
    if (num != num) {
        spm_memcpy(num_buff, ERROR_NAN, 5);
        return;
    }

    /* Maximum float number supported is 1e9, otherwise overflow 32 bits */
    if ((num > MAX_FLOAT_NUM) || (num < -MAX_FLOAT_NUM)) {
        spm_memcpy(num_buff, ERROR_NOT_SUPPORTED, 13);
        return;
    }

    /* Check negative number */
    if (num < 0) {
        f_neg = true;
        num = 0 - num;
    }

    /* Break down */
    int ipart = (int)num;
    float part = (num - ipart) * MAX_DECIMAL_NUM;
    int fpart = (int)part;
    float rpart = part - fpart;
    /* Round check */
    if (rpart > 0.5) {
        fpart += 1;
    }

    num_buff[count++] = '\n';
    num_buff[count++] = '\r';

    k = MAX_DECIMAL_BITS;
    /* Fraction part */
    while (count < MAX_DIGIT_BITS_F) {
        --k;
        num_buff[count++] = '0' + (fpart % 10);
        if (!(fpart /= 10U)) {
            break;
        }
    }

    /* Adding extra 0s for decimal part starting with zero, e.g.0.000XXX */
    while ((count < MAX_DIGIT_BITS_F) && (k-- > 0)) {
        num_buff[count++] = '0';
    }

    /* Radix point */
    if (count < MAX_DIGIT_BITS_F) {
        num_buff[count++] = '.';
    }

    /* Integer part */
    while (count < MAX_DIGIT_BITS_F) {
        num_buff[count++] = '0' + (ipart % 10);
        if (!(ipart /= 10)) {
            break;
        }
    }

    /* Add sign for negative number */
    if (count < MAX_DIGIT_BITS_F) {
        if (f_neg) {
            num_buff[count++] = '-';
        }
    }

    /* Reverse */
    j = count;
    i = 0;
    while (i < j) {
        temp = num_buff[i];
        num_buff[i] = num_buff[j];
        num_buff[j] = temp;
        i++;
        j--;
    }
}

int32_t spm_log_msgvalf(const char *msg, size_t len, double value)
{
    int32_t result_msg = 0, result_val;
    char value_str[MAX_DIGIT_BITS_F];

    if (msg && len) {
        result_msg = tfm_hal_output_spm_log(msg, len);
        if (result_msg < TFM_HAL_SUCCESS) {
            return result_msg;
        }
    }

    spm_memset(value_str, 0, MAX_DIGIT_BITS_F);
    ftoa(value, value_str);
    result_val = tfm_hal_output_spm_log(value_str,
                                        MAX_DIGIT_BITS_F);
    if (result_val < TFM_HAL_SUCCESS) {
        return result_val;
    }

    return (result_msg + result_val);
}
#endif /* TFM_SYSTEM_FP >= 1 */
