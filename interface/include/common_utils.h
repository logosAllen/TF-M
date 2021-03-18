/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __COMMON_UTILS_H__
#define __COMMON_UTILS_H__

#ifdef __cplusplus
extern "C" {
#endif

#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof(arr[0]))
#define IOVEC_LEN(x) (uint32_t)ARRAY_SIZE(x)

#ifdef __cplusplus
}
#endif

#endif /* __COMMON_UTILS_H__ */
