/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "rss_comms_host_hal.h"

#include "device_definition.h"
#include "mhu.h"
#include "tfm_spm_log.h"

#define MHU_SCP_READY_SIGNAL_CHANNEL 1
#define MHU_SCP_READY_SIGNAL_PAYLOAD 0x1

enum tfm_plat_err_t rss_comms_host_hal_init(void)
{
    /* Host requires no additional initialization. */
    return TFM_PLAT_ERR_SUCCESS;
}
