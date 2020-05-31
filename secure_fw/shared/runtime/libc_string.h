/*
 * Copyright (c) 2019-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_LIBC_STRING_H__
#define __TFM_LIBC_STRING_H__

#include <stddef.h>

/**
 * \brief   This function moves 'n' bytes from 'src' to 'dest'.
 *
 * \param[out]  dest        Destination address
 * \param[in]   src         Source address
 * \param[in]   n           Number of bytes to be moved
 *
 * \retval      dest        Destination address
 * \note                    Memory overlap has been taken into consideration
 *                          and processed properly in the function.
 */
void *tfm_libc_memmove(void *dest, const void *src, size_t n);

/**
 * \brief   This function copies 'n' bytes from 'src' to 'dest'.
 *
 * \param[out]  dest        Destination address
 * \param[in]   src         Source address
 * \param[in]   n           Number of bytes to be copied
 *
 * \retval      dest        Destination address
 * \note                    No overlap consideration.
 */
void *tfm_libc_memcpy(void *dest, const void *src, size_t n);

/**
 * \brief   Compare the first 'n' bytes of the memory areas 's1' and 's2'.
 *
 * \param[in]   s1          The address of the first memory area
 * \param[in]   s2          The address of the second memory area
 * \param[in]   n           The size(Byte) to compare
 *
 * \retval > 0              The first n bytes of s1 great than the first n
 *                          bytes of s2
 * \retval < 0              The first n bytes of s1 less than the first n
 *                          bytes of s2
 * \retval = 0              The first n bytes of s1 equal to the first n
 *                          bytes of s2
 */
int tfm_libc_memcmp(const void *s1, const void *s2, size_t n);

/**
 * \brief   Set 'n' bytes value 'c' into memory 's'.
 *
 * \param[in]   s           The address of the memory area.
 * \param[in]   c           The content to be set. Only lower 8 bits are used.
 * \param[in]   n           The size(Byte) to set.
 *
 * \retval      dest        Destination address
 *
 */
void *tfm_libc_memset(void *s, int c, size_t n);

#endif /* __TFM_LIBC_STRING_H__ */
