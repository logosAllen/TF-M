/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PLATFORM_FATAL_ERROR_H__
#define __PLATFORM_FATAL_ERROR_H__

#include <stdint.h>
#include <stddef.h>

#include "rse_subplatform_fatal_error.h"

#include "device_definition.h"

#ifdef HALT_ON_FATAL_ERROR

#define ERROR_HALT() do { \
    while(1); \
} while(0);

#else

#define ERROR_HALT() do { \
} while(0);

#endif /* HALT_ON_FATAL_ERROR */

#ifdef RSE_LOG_ERR_FILE_AND_LINE
#define ERR_FILE __FILE__
#define ERR_LINE __LINE__
#else
#define ERR_FILE NULL
#define ERR_LINE 0
#endif /* RSE_LOG_ERR_FILE_AND_LINE */

void rse_platform_log_err(char *file, uint32_t line, uint32_t err, void *sp, bool is_fatal);

#ifdef LOG_FATAL_ERRORS

#define FATAL_ERR(x) do { \
    uint32_t foo; \
    rse_platform_log_err(ERR_FILE, ERR_LINE, x, &foo, true); \
    ERROR_HALT(); \
} while(0);

#else

#define FATAL_ERR(x) ERROR_HALT();

#endif /* LOG_FATAL_ERRORS */

#ifdef LOG_NONFATAL_ERRORS

#define NONFATAL_ERR(x) do { \
    uint32_t foo; \
    rse_platform_log_err(ERR_FILE, ERR_LINE, x, &foo, false); \
} while(0);

#else

#define NONFATAL_ERR(x)

#endif /* LOG_NONFATAL_ERRORS */

#endif /* __PLATFORM_FATAL_ERROR_H__ */
