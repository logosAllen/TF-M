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

#ifdef LOG_ERRORS

void rse_platform_log_fatal_err(uint32_t err, void *sp);

#define FATAL_ERR(x) do { \
    uint32_t foo; \
    rse_platform_log_fatal_err(x, &foo); \
    ERROR_HALT(); \
} while(0);

/* If this is enabled in ROM, it's not acceptable to run this code in a
 * non-error path. As such, non-fatal errors are not handled.
 */
#define NONFATAL_ERR(x)

#else

#define FATAL_ERR(x) ERROR_HALT();
#define NONFATAL_ERR(x)

#endif /* LOG_ERRORS */

#endif /* __PLATFORM_FATAL_ERROR_H__ */
