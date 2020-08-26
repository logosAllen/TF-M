/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_ISOLATION_H__
#define __TFM_HAL_ISOLATION_H__

#include "tfm_hal_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TFM_HAL_ACCESS_EXECUTABLE       0x1
#define TFM_HAL_ACCESS_READABLE         0x2
#define TFM_HAL_ACCESS_WRITABLE         0x4
#define TFM_HAL_ACCESS_UNPRIVILEGED     0x8
#define TFM_HAL_ACCESS_PRIVILEGED       0x10
#define TFM_HAL_ACCESS_DEVICE           0x20

#define TFM_HAL_ACCESS_PRIVILEGED_UNPRIVILEGED_RW (TFM_HAL_ACCESS_PRIVILEGED |\
                                                   TFM_HAL_ACCESS_UNPRIVILEGED |\
                                                   TFM_HAL_ACCESS_READABLE |\
                                                   TFM_HAL_ACCESS_WRITABLE)
#define TFM_HAL_ACCESS_PRIVILEGED_UNPRIVILEGED_RO (TFM_HAL_ACCESS_PRIVILEGED |\
                                                   TFM_HAL_ACCESS_UNPRIVILEGED |\
                                                   TFM_HAL_ACCESS_READABLE)

#define TFM_HAL_ACCESS_PRIVILEGED_RW              (TFM_HAL_ACCESS_PRIVILEGED |\
                                                   TFM_HAL_ACCESS_READABLE |\
                                                   TFM_HAL_ACCESS_WRITABLE)
#define TFM_HAL_ACCESS_PRIVILEGED_RO              (TFM_HAL_ACCESS_PRIVILEGED |\
                                                   TFM_HAL_ACCESS_READABLE)

enum tfm_hal_status_t tfm_hal_isolation_init(void);

enum tfm_hal_status_t tfm_hal_enable_memory_access(uint32_t base,
                                                   uint32_t limit,
                                                   uint32_t attr,
                                                   uint32_t idx);

enum tfm_hal_status_t tfm_hal_disable_memory_access(uint32_t idx);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_ISOLATION_H__ */
