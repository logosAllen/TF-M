/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <assert.h>
#include "device_definition.h"
#include "rse_comms_get_mhu.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

static const struct mhu_v3_x_dev_t *sender_devices[] = {
    &MHU_RSE_TO_SCP_DEV,
    &MHU_RSE_TO_AP_MONITOR_DEV,
    &MHU_RSE_TO_AP_NS_DEV,
};

const void *rse_comms_get_mhu_send(link_id_t link_id)
{
    assert((link_id >= 1) && ((link_id - 1) < ARRAY_SIZE(sender_devices)));

    return sender_devices[link_id - 1];
}

static const struct mhu_v3_x_dev_t *receiver_devices[] = {
    &MHU_SCP_TO_RSE_DEV,
    &MHU_AP_MONITOR_TO_RSE_DEV,
    &MHU_AP_NS_TO_RSE_DEV
};

const void *rse_comms_get_mhu_receive(link_id_t link_id)
{
    assert((link_id >= 1) && ((link_id - 1) < ARRAY_SIZE(receiver_devices)));

    return receiver_devices[link_id - 1];
}
