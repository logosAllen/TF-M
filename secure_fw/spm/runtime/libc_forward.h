/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __LIBC_FORWARD_H__
#define __LIBC_FORWARD_H__

#include <stddef.h>

#define tfm_libc_memcpy    spm_memcpy
#define tfm_libc_memset    spm_memset

/* Indicate forward the prototype in libc_string.h */
#define TFM_FORWARD_RUNTIME_API_NAME

/* Prototypes for SPM usage */
void *spm_memcpy(void *dst, const void *src, size_t n);
void *spm_memset(void *s, int c, size_t n);

#endif /* __LIBC_FORWARD_H__ */
