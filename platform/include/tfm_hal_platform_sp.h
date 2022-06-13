/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_PLATFORM_SP_H__
#define __TFM_HAL_PLATFORM_SP_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "tfm_hal_defs.h"
#include "tfm_plat_nv_counters.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Check if a client has permission to access an NV Counter.
 *
 * \param [in] client_id      ID of the client to check.
 * \param [in] nv_counter_no  ID of the NV counter to check.
 * \param [in] is_read        Whether the access is a read only, to allow for
 *                            different read/write permissions.
 *
 * \return A status code as specified in \ref tfm_hal_status_t
 * \retval TFM_HAL_SUCCESS              The client has access to the counter
 *                                      for the given operation.
 * \retval TFM_HAL_ERROR_NOT_SUPPORTED  The client does not have access, or
 *                                      another error occurred.
 */
enum tfm_hal_status_t tfm_hal_platform_sp_nv_counter_check(
        int32_t client_id,
        enum tfm_nv_counter_t nv_counter_no,
        bool is_read);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_PLATFORM_SP_H__ */
