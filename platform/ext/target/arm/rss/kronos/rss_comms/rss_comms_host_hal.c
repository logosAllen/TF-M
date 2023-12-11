/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "rss_comms_host_hal.h"

enum tfm_plat_err_t rss_comms_host_hal_init(void)
{
    /* Host requires no additional initialization. */
    return TFM_PLAT_ERR_SUCCESS;
}
