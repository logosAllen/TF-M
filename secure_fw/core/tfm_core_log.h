/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_LOG_H__
#define __TFM_CORE_LOG_H__

#include <stddef.h>

/**
 * \brief Put the string.
 *
 * \param[in] str               Pointer to the string to be printed.
 *
 * \retval void
 */
void tfm_core_log_puts(const char *str);

/**
 * \brief Put the char.
 *
 * \param[in] ch                The char to be printed.
 *
 * \retval void
 */
void tfm_core_log_putc(const char ch);

/**
 * \brief Put the buffer.
 *
 * \param[in] str               Pointer to the string to be printed.
 * \param[in] n                 Number of characters to print.
 *
 * \retval void
 */
void tfm_core_log_put_buf(const char *str, size_t n);

/**
 * \brief Put the number in hex format.
 *
 * \param[in] num               Number to be printed.
 *
 * \retval void
 */
void tfm_core_log_hex(uint32_t num);

#endif /* __TFM_CORE_LOG_H__ */
