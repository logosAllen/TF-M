/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_plat_provisioning.h"

#include "region_defs.h"
#include "rse_provisioning_message_handler.h"
#include "rse_provisioning_comms.h"
#include "device_definition.h"
#include "tfm_log.h"
#include "tfm_hal_platform.h"

#define PROVISIONING_MESSAGE_START (VM0_BASE_S + OTP_DMA_ICS_SIZE)
#define RSE_PROVISIONING_MESSAGE_MAX_SIZE (VM1_BASE_S - PROVISIONING_MESSAGE_START)

static const struct rse_provisioning_message_t *provisioning_message =
(const struct rse_provisioning_message_t *)PROVISIONING_MESSAGE_START;



void tfm_plat_provisioning_check_for_dummy_keys(void)
{
}

int tfm_plat_provisioning_is_required(void)
{
    enum lcm_error_t err;
    enum lcm_lcs_t lcs;
    bool provisioning_required;

    err = lcm_get_lcs(&LCM_DEV_S, &lcs);
    if (err != LCM_ERROR_NONE) {
        return err;
    }

    provisioning_required = (lcs == LCM_LCS_CM || lcs == LCM_LCS_DM);

    return provisioning_required;
}

enum tfm_plat_err_t tfm_plat_provisioning_perform(void)
{
    INFO("Beginning RSE provisioning\n");
    enum tfm_plat_err_t err;
    size_t msg_len;

    if (provisioning_message->data_length != 0 &&
        provisioning_message->type == RSE_PROVISIONING_MESSAGE_TYPE_BLOB)
    {
        err = handle_provisioning_message(provisioning_message,
                                          RSE_PROVISIONING_MESSAGE_MAX_SIZE);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    } else {
        err = provisioning_comms_receive(provisioning_message,
                                         RSE_PROVISIONING_MESSAGE_MAX_SIZE,
                                         &msg_len);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = handle_provisioning_message(provisioning_message, msg_len);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    tfm_hal_system_reset();

    return TFM_PLAT_ERR_SUCCESS;
}
