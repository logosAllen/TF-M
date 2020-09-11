/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_MPU_COMMON_H__
#define __TFM_HAL_MPU_COMMON_H__

#include <stdint.h>
#include "tfm_plat_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Sets up the static boundaries inside SPE */
enum tfm_plat_err_t tfm_mpu_setup_spe_static_boundaries(void);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_MPU_COMMON_H__ */
