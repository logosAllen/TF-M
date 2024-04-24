/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "rse_comms_mhu_mapping.h"

static const void *mhu_id_to_mhu_sender_dev_mapping[RSE_MHU_AMOUNT] = {
#ifdef MHU_AP_MONITOR_TO_RSE
    [0] = &MHU_RSE_TO_AP_MONITOR_DEV,
#endif /* MHU_AP_MONITOR_TO_RSE */
#ifdef MHU_AP_MONITOR_TO_RSE
    [1] = &MHU_RSE_TO_AP_NS_DEV,
#endif /* MHU_AP_MONITOR_TO_RSE */
};

static const void *mhu_id_to_mhu_receiver_dev_mapping[RSE_MHU_AMOUNT] = {
#ifdef MHU_AP_MONITOR_TO_RSE
    [0] = &MHU_AP_MONITOR_TO_RSE_DEV,
#endif /* MHU_AP_MONITOR_TO_RSE */
#ifdef MHU_AP_MONITOR_TO_RSE
    [1] = &MHU_AP_NS_TO_RSE_DEV,
#endif /* MHU_AP_MONITOR_TO_RSE */
};

void *mhu_id_to_mhu_sender_dev(uint32_t mhu_idx)
{
    return mhu_id_to_mhu_sender_dev_mapping[mhu_idx];
}

void *mhu_id_to_mhu_receiver_dev(uint32_t mhu_idx)
{
    return mhu_id_to_mhu_receiver_dev_mapping[mhu_idx];
}
