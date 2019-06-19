/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_LOG_H__
#define __TFM_CORE_LOG_H__

#ifdef TFM_CORE_DEBUG
#define TFM_CORE_LOG_STR(str) tfm_core_log_puts(str)
#define TFM_CORE_LOG_HEX(num) tfm_core_log_hex(num)
#else
#define TFM_CORE_LOG_STR(str)
#define TFM_CORE_LOG_HEX(num)
#endif

void tfm_core_log_puts(const char *str);
void tfm_core_log_putc(const char ch);
void tfm_core_log_put_buf(const char *str, size_t sz);
void tfm_core_log_hex(uint32_t num);

#endif /* __TFM_CORE_LOG_H__ */
