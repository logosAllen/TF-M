/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "host_system.h"
#include "platform_irq.h"
#include "mhu_v3_x.h"
#include "device_definition.h"

#include <inttypes.h>

enum mhu_scp_rss_doorbell_channel {
    MHU_SCP_RSS_RESERVED_CHANNEL_ID=0,
    MHU_SCP_RSS_SYSTOP_ON_CHANNEL_ID=1,
    MHU_SCP_RSS_CHANNEL_COUNT,
};

#define MHU_SCP_SYSTOP_FLAG 0x1

static int mhu_scp_rss_systop_on_doorbell_handler(uint32_t value) {
    /* Only flag 0 is used to indicate SYSTOP ON */
    if ((value & MHU_SCP_SYSTOP_FLAG) != MHU_SCP_SYSTOP_FLAG) {
        return 1;
    }

    host_system_scp_signal_ap_ready();

    return 0;
}

/* Array of function pointers to call if a message is received on a channel */
static int (*mhu_scp_rss_doorbell_vector[MHU_SCP_RSS_CHANNEL_COUNT]) (uint32_t) = {
    [MHU_SCP_RSS_SYSTOP_ON_CHANNEL_ID] = mhu_scp_rss_systop_on_doorbell_handler,
};

/* Function to handle the SCP to RSS MHUv3 combined MBX interrupt */
void CMU_MHU4_Receiver_Handler(void)
{
    uint32_t ch = 0, value = 0, mask = 0x1;
    enum mhu_v3_x_error_t status;

    for (ch = 0; ch < MHU_SCP_RSS_CHANNEL_COUNT; ch++) {
        /* Read the doorbell channel value */
        status = mhu_v3_x_doorbell_read(&MHU_V3_SCP_TO_RSS_DEV, ch, &value);
        if (status != MHU_V_3_X_ERR_NONE) {
            break;
        }

        if (value != 0){
            /* Handle the ATU requests from MSCP */
            status = mhu_scp_rss_doorbell_vector[ch](value);
            if (status != 0) {
                /* Update mask value to clear the doorbell */
                mask = value;
                break;
            }
            break;
        }
    }

    /* Clear the pending interrupt */
    status = mhu_v3_x_doorbell_clear(&MHU_V3_SCP_TO_RSS_DEV, ch, mask);
    if (status != MHU_V_3_X_ERR_NONE) {
    }

    NVIC_ClearPendingIRQ(CMU_MHU4_Receiver_IRQn);
}
