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
#include "rse_otp_dev.h"
#include "tfm_plat_otp.h"
#include "rse_kmu_slot_ids.h"
#include "rse_kmu_keys.h"
#include "rse_provisioning_rotpk.h"

#define PROVISIONING_MESSAGE_START (VM0_BASE_S + OTP_DMA_ICS_SIZE)
#define RSE_PROVISIONING_MESSAGE_MAX_SIZE (VM1_BASE_S - PROVISIONING_MESSAGE_START)

static const struct rse_provisioning_message_t *provisioning_message =
(const struct rse_provisioning_message_t *)PROVISIONING_MESSAGE_START;

static inline bool blob_is_personalized(const struct rse_provisioning_message_blob_t *blob)
{
    return (((blob->metadata >> 30) & 0b11) == RSE_PROVISIONING_BLOB_TYPE_PERSONALIZED);
}

static enum tfm_plat_err_t aes_setup_key(const struct rse_provisioning_message_blob_t *blob,
                                         uint32_t *key_id)
{
    enum tfm_plat_err_t err;
    uint8_t *context;
    size_t context_len;

    err = tfm_plat_otp_secure_provisioning_start();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (blob_is_personalized(blob)) {
        context     = (uint8_t *)&P_RSE_OTP_SOC->unique_id;
        context_len = sizeof(P_RSE_OTP_SOC->unique_id);
    } else {
        context     = NULL;
        context_len = 0;
    }

    *key_id = RSE_KMU_SLOT_PROVISIONING_KEY;

    switch(blob->purpose) {
    case RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_CM_PROVISIONING:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_COMBINED_PROVISIONING:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_COMBINED_PROVISIONING:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_ENABLE_DEBUG:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_ENTER_TCI_MODE_TEMPORARILY:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_SET_TCI_MODE_PERMANENTLY:
#ifdef RSE_CM_REQUIRES_PERSONALIZED_BLOBS
        if (context == NULL) {
            FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_DERIVATION_CM_NOT_PERSONALIZED);
            return TFM_PLAT_ERR_PROVISIONING_DERIVATION_CM_NOT_PERSONALIZED;
        }
#endif
        return rse_setup_cm_provisioning_key(context, context_len);
    case RSE_PROVISIONING_MESSAGE_PURPOSE_DM_PROVISIONING:
    case RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_DM_PROVISIONING:
#ifdef RSE_DM_REQUIRES_PERSONALIZED_BLOBS
        if (context == NULL) {
            FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_DERIVATION_DM_NOT_PERSONALIZED);
            return TFM_PLAT_ERR_PROVISIONING_DERIVATION_DM_NOT_PERSONALIZED;
        }
#endif
        return rse_setup_dm_provisioning_key(context, context_len);
    default:
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_PURPOSE;
    }
}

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

    struct provisioning_message_handler_config config = {
        .blob_handler = &default_blob_handler,
    };

    struct default_blob_handler_ctx_t ctx = {
        .setup_aes_key = aes_setup_key,
#ifdef RSE_PROVISIONING_ENABLE_ECDSA_SIGNATURES
        .get_rotpk = provisioning_rotpk_get,
#endif
    };

    if (provisioning_message->header.data_length != 0)
    {
        err = handle_provisioning_message(provisioning_message,
                                          RSE_PROVISIONING_MESSAGE_MAX_SIZE,
                                          &config, (void *)&ctx);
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

        err = handle_provisioning_message(provisioning_message,
                                          RSE_PROVISIONING_MESSAGE_MAX_SIZE,
                                          &config, (void *)&ctx);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    tfm_hal_system_reset();

    return TFM_PLAT_ERR_SUCCESS;
}
