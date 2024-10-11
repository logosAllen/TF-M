/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_PLATFORM_SP_NV_COUNTER_PERMISSIONS_H__
#define __TFM_PLAT_PLATFORM_SP_NV_COUNTER_PERMISSIONS_H__

#include <stdint.h>
#include <stdbool.h>

#include "tfm_plat_nv_counters.h"

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_platform_err_t nv_counter_permissions_check(int32_t client_id,
                                                     enum tfm_nv_counter_t nv_counter_no,
                                                     bool is_read);

enum tfm_plat_err_t ns_counter_idx_to_counter_id(uint32_t ns_counter_idx,
                                                 enum tfm_nv_counter_t *counter_id);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_PLATFORM_SP_NV_COUNTER_PERMISSIONS_H__ */
