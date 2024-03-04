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

#ifdef PLATFORM_FATAL_ERROR_HANDLER
#include "platform_fatal_error.h"
#else

#ifdef HALT_ON_FATAL_ERROR

#define ERROR_HALT() do { \
    while(1); \
} while(0);

#else

#define ERROR_HALT() do { \
} while(0);

#endif /* HALT_ON_FATAL_ERROR */

#ifdef LOG_FATAL_ERRORS
#define FATAL_ERR(x) do { \
    extern uint32_t stdio_is_initialized; \
    if (stdio_is_initialized) { \
        printf("[ERR] Fatal error at %s:%d (%08X)\r\n", __FILE__, __LINE__, x); \
    } \
    ERROR_HALT(); \
} while(0);
#else
#define FATAL_ERR(x) ERROR_HALT();
#endif /* LOG_FATAL_ERRORS */

#ifdef LOG_NONFATAL_ERRORS
#define NONFATAL_ERR(x) do { \
    extern uint32_t stdio_is_initialized; \
    if (stdio_is_initialized) { \
        printf("[WRN] Non-Fatal error at %s:%d (%08X)\r\n", __FILE__, __LINE__, x); \
    } \
} while(0);
#else
#define NONFATAL_ERR(x)
#endif /* LOG_NONFATAL_ERRORS */

#endif /* PLATFORM_FATAL_ERROR_HANDLER */

#endif /* __FATAL_ERROR_H__ */
