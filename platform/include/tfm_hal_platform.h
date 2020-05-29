/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_PLATFORM_H__
#define __TFM_HAL_PLATFORM_H__

#include <stddef.h>
#include "tfm_hal_defs.h"

/* Memory information type */
enum tfm_hal_meminfo_t {
    TFM_HAL_MEMINFO_NS_ENTRY_AREA = 1,
    TFM_HAL_MEMINFO_NS_LAUNCH_ADDR,
    TFM_HAL_MEMINFO_PARTITION_META_POINTER
};

/**
 * \brief Retrieves specific platform profile.
 *
 * \param[in] type                      Which target want to retrieve.
 * \param[out] base                     The base address of the target.
 * \param[out] len                      The length of the target.
 *
 * \retval TFM_HAL_SUCCESS              Success.
 * \retval TFM_HAL_ERROR_GENERIC        Fail.
 * \retval TFM_HAL_ERROR_INVALID_INPUT  Invalid input parameter.
 */
tfm_hal_status_t tfm_hal_get_meminfo(enum tfm_hal_meminfo_t type,
                                     uintptr_t *base, size_t *len);

#endif /* __TFM_HAL_PLATFORM_H__ */
