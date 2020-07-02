/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_DEFS_H__
#define __TFM_HAL_DEFS_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t tfm_hal_status_t;

#define TFM_HAL_SUCCESS                 ((tfm_hal_status_t)0)
#define TFM_HAL_ERROR_GENERIC           ((tfm_hal_status_t)-1)
#define TFM_HAL_ERROR_NOT_INIT          ((tfm_hal_status_t)-2)
#define TFM_HAL_ERROR_INVALID_INPUT     ((tfm_hal_status_t)-3)
#define TFM_HAL_ERROR_NOT_SUPPORTED     ((tfm_hal_status_t)-4)
#define TFM_HAL_ERROR_BAD_STATE         ((tfm_hal_status_t)-5)
#define TFM_HAL_ERROR_MAX_VALUE         ((tfm_hal_status_t)-6)
#define TFM_HAL_ERROR_MEM_FAULT         ((tfm_hal_status_t)-7)

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_DEFS_H__ */
