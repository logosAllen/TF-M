/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __LIBC_FORWARD_H__
#define __LIBC_FORWARD_H__

#include <string.h>

#define tfm_libc_memcpy    memcpy
#define tfm_libc_memset    memset
#define tfm_libc_memset    memcmp
#define tfm_libc_memset    memmove

/* Indicating forward the prototype in libc_string.h */
#define TFM_FORWARD_RUNTIME_API_NAME

#endif /* __LIBC_FORWARD_H__ */