/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __RSS_COMMS_HOST_HAL_H__
#define __RSS_COMMS_HOST_HAL_H__

#include "tfm_plat_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Host specific initialization for RSS comms
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rss_comms_host_hal_init(void);

#ifdef __cplusplus
}
#endif

#endif /* __RSS_COMMS_HOST_HAL_H__ */
