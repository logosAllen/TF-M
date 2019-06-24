/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CORE_UTILS_H__
#define __TFM_CORE_UTILS_H__

#include <stdio.h>
#include <stdint.h>

/**
 * \brief   memory copy function for TF-M core
 *
 * \param[in] dest          destination address of memory
 * \param[in] src           source address of memory
 * \param[in] n             number of bytes to be copied
 *
 * \retval                  destination address of memory
 */
void *tfm_core_util_memcpy(void *dest, const void *src, size_t n);

/**
 * \brief   memory set function for TF-M core
 *
 * \param[in] s             destination address of memory
 * \param[in] c             value to be written to memory
 * \param[in] n             number of bytes to be wirtten
 *
 * \retval                  destination address of memory
 */
void *tfm_core_util_memset(void *s, int c, size_t n);

#endif
