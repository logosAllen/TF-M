/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_DEFS_H__
#define __TFM_HAL_DEFS_H__

#include <stdint.h>

typedef int32_t tfm_hal_status_t;

/* Status codes */
#define TFM_HAL_SUCCESS             ((tfm_hal_status_t)0)
#define TFM_HAL_ERROR_GENERIC_ERROR ((tfm_hal_status_t)-1)
#define TFM_HAL_ERROR_NOT_INIT      ((tfm_hal_status_t)-2)
#define TFM_HAL_ERROR_INVALID_INPUT ((tfm_hal_status_t)-3)
#define TFM_HAL_ERROR_NOT_SUPPORTED ((tfm_hal_status_t)-4)
#define TFM_HAL_ERROR_BAD_STATE     ((tfm_hal_status_t)-5)
#define TFM_HAL_ERROR_MAX_VALUE     ((tfm_hal_status_t)-6)
#define TFM_HAL_ERROR_MEM_CHECK     ((tfm_hal_status_t)-7)

#endif /* __TFM_HAL_DEFS_H__ */
