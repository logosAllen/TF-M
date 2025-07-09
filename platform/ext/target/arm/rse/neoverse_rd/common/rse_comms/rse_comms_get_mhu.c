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

static const struct mhu_v2_x_dev_t *sender_devices[] = {
    &MHU_RSE_TO_RSE_SENDER_DEVS[0],
#if MHU_RSE_TO_RSE_SIDEBAND_SENDER_COUNT > 1
    &MHU_RSE_TO_RSE_SENDER_DEVS[1],
#endif
#if MHU_RSE_TO_RSE_SIDEBAND_SENDER_COUNT > 1
    &MHU_RSE_TO_RSE_SENDER_DEVS[2],
#endif
};

const void *rse_comms_get_mhu_send(link_id_t link_id)
{
    assert((link_id >= 1) && ((link_id - 1) < ARRAY_SIZE(sender_devices)));

    return sender_devices[link_id - 1];
}

static const struct mhu_v2_x_dev_t *receiver_devices[] = {
    &MHU_RSE_TO_RSE_RECEIVER_DEVS[0],
#if MHU_RSE_TO_RSE_SIDEBAND_RECEIVER_COUNT > 1
    &MHU_RSE_TO_RSE_RECEIVER_DEVS[1],
#endif
#if MHU_RSE_TO_RSE_SIDEBAND_RECEIVER_COUNT > 2
    &MHU_RSE_TO_RSE_RECEIVER_DEVS[2],
#endif
};

const void *rse_comms_get_mhu_receive(link_id_t link_id)
{
    assert((link_id >= 1) && ((link_id - 1) < ARRAY_SIZE(receiver_devices)));

    return receiver_devices[link_id - 1];
}
