/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __FATAL_ERROR_H__
#define __FATAL_ERROR_H__

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HALT_ON_FATAL_ERROR
#define LOG_ERRORS

#ifdef HALT_ON_FATAL_ERROR

#define ERROR_HALT() do { \
    while(1); \
} while(0);

#else

#define ERROR_HALT() do { \
} while(0);

#endif

#ifdef LOG_ERRORS

#define FATAL_ERR(x) do { \
    extern int stdio_is_initialized; \
    if (stdio_is_initialized) { \
        printf("[ERR] Fatal error at %s:%d (%s)\r\n", __FILE__, __LINE__, #x); \
    } \
    ERROR_HALT(); \
} while(0); x;

#define NONFATAL_ERR(x) do { \
    extern int stdio_is_initialized; \
    if (stdio_is_initialized) { \
        printf("[WRN] Non-Fatal error at %s:%d (%s)\r\n", __FILE__, __LINE__, #x); \
    } \
} while(0); x;

#else

#define FATAL_ERR(x) ERROR_HALT;x
#define NONFATAL_ERR(x) x

#endif

#ifdef __cplusplus
}
#endif

#endif /* __FATAL_ERROR_H__ */
