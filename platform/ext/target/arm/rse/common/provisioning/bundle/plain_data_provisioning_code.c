/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>

#include "platform_error_codes.h"
#include "region_defs.h"
#include "rse_provisioning_message.h"
#include "rse_provisioning_message_handler.h"
#include "rse_provisioning_plain_data_handler.h"
#include "rse_provisioning_comms.h"
#include "tfm_log.h"


__attribute__((section("DO_PROVISION"))) enum tfm_plat_err_t do_provision(void) {
    enum tfm_plat_err_t err;
    const struct rse_provisioning_message_t *provisioning_message =
    (const struct rse_provisioning_message_t *)PROVISIONING_MESSAGE_START;

    struct provisioning_message_handler_config config = {
        .plain_data_handler = &default_plain_data_handler,
    };

    INFO("Provisioning plain data message\n");

    err = provisioning_comms_init(provisioning_message, RSE_PROVISIONING_MESSAGE_MAX_SIZE);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = provisioning_comms_receive_commands_blocking();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    /* FixMe: Check if the current way of handling blobs can result in running
    *        a malformed blob in case a reset happens in the middle of an
    *        operation which has already written the blob header
    */
    err = handle_provisioning_message(provisioning_message,
                                    RSE_PROVISIONING_MESSAGE_MAX_SIZE,
                                    &config, NULL);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        memset((void *)provisioning_message, 0, RSE_PROVISIONING_MESSAGE_MAX_SIZE);
        message_handling_status_report_error(PROVISIONING_REPORT_STEP_PARSE_PLAIN_DATA, err);
        return err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}
