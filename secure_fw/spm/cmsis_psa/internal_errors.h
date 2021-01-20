/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __INTERNAL_ERRORS_H__
#define __INTERNAL_ERRORS_H__

#include <common/core_error_base.h>

/* IPC internal return status */
#define CORE_ERROR_BAD_PARAMETERS        ((CORE_SUCCESS) - 1)
#define CORE_ERROR_SHORT_BUFFER          ((CORE_SUCCESS) - 2)
#define CORE_ERROR_VERSION               ((CORE_SUCCESS) - 3)
#define CORE_ERROR_MEMORY_CHECK          ((CORE_SUCCESS) - 4)
#define CORE_ERROR_GENERIC               ((CORE_SUCCESS) - 5)

#endif /* __TFM_INTERNAL_ERRORS_H__ */
