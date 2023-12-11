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
    enum mhu_error_t err;

    err = mhu_init_sender(&MHU_V3_RSS_TO_SCP_DEV);
    if (err != MHU_ERR_NONE) {
        SPMLOG_ERRMSGVAL("[COMMS] RSS to SCP MHU driver init failed: ", err);
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    /*
     * Send doorbell to SCP to indicate that the RSS initialization is
     * complete and that the SCP can release the LCPs and turn on the
     * primary AP core.
     */
    err = mhu_v3_x_doorbell_write(&MHU_V3_RSS_TO_SCP_DEV,
                                  MHU_SCP_READY_SIGNAL_CHANNEL,
                                  MHU_SCP_READY_SIGNAL_PAYLOAD);

    if (err != MHU_V_3_X_ERR_NONE) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }
    SPMLOG_DBGMSG("[COMMS] RSS-->SCP doorbell set!");

    return TFM_PLAT_ERR_SUCCESS;
}
