/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "tfm_plat_platform_sp_nv_counter_permissions.h"

#include "platform_sp.h"
#include "load/partition_defs.h"

enum tfm_platform_err_t nv_counter_permissions_check(int32_t client_id,
                                                     enum tfm_nv_counter_t nv_counter_no,
                                                     bool is_read)
{
    /* Not used currently */
    (void)is_read;

#ifdef TFM_PARTITION_PROTECTED_STORAGE
    if (nv_counter_no > PLAT_NV_COUNTER_PS_0 && nv_counter_no <= PLAT_NV_COUNTER_PS_2) {
        if (client_id == TFM_SP_PS) {
            return TFM_PLATFORM_ERR_SUCCESS;
        } else {
            return TFM_PLATFORM_ERR_NOT_SUPPORTED;
        }
    }
#endif /* TFM_PARTITION_PROTECTED_STORAGE */

    if (nv_counter_no > PLAT_NV_COUNTER_HOST_0 && nv_counter_no <= PLAT_NV_COUNTER_HOST_MAX) {
        if (client_id < 0) {
            return TFM_PLATFORM_ERR_SUCCESS;
        } else {
            return TFM_PLATFORM_ERR_NOT_SUPPORTED;
        }
    }

    return TFM_PLATFORM_ERR_NOT_SUPPORTED;
}

enum tfm_plat_err_t ns_counter_idx_to_counter_id(uint32_t ns_counter_idx,
                                                 enum tfm_nv_counter_t *counter_id)
{
    if (ns_counter_idx > RSE_NV_COUNTER_HOST_AMOUNT) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    *counter_id = PLAT_NV_COUNTER_HOST_0 + ns_counter_idx;

    return TFM_PLAT_ERR_SUCCESS;
}
