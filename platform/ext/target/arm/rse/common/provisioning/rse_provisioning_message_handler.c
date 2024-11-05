/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "rse_provisioning_message_handler.h"

#include "rse_provisioning_message.h"
#include "rse_provisioning_rotpk.h"
#include "rse_provisioning_config.h"
#include "cc3xx_drv.h"
#include "device_definition.h"
#include "rse_kmu_slot_ids.h"
#include "rse_kmu_keys.h"
#include "tfm_log.h"
#include "region_defs.h"
#include "fatal_error.h"
#include "tfm_hal_platform.h"
#include "rse_otp_dev.h"

#include <string.h>

static enum tfm_plat_err_t is_blob_valid_for_lcs(const struct rse_provisioning_message_blob_t *blob,
                                                 enum lcm_lcs_t lcs, enum lcm_tp_mode_t tp_mode)
{
    if (blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_ENABLE_DEBUG) {
        return TFM_PLAT_ERR_SUCCESS;
    }

    if (blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_ENTER_TCI_MODE_TEMPORARILY) {
        return TFM_PLAT_ERR_SUCCESS;
    }

#ifdef RSE_CM_DEBUG_CLOSED
    if (tp_mode == LCM_TP_MODE_VIRGIN
     && blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_SET_TCI_MODE_PERMANENTLY) {
        return TFM_PLAT_ERR_SUCCESS;
    }
#endif

    if (tp_mode == LCM_TP_MODE_PCI) {
        if (lcs == LCM_LCS_CM
         && blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }

        if (lcs == LCM_LCS_DM
         && blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_DM_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }

        if (blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_COMBINED_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }
    }

    if (tp_mode == LCM_TP_MODE_TCI) {
        if (lcs == LCM_LCS_CM
         && blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_CM_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }

        if (lcs == LCM_LCS_DM
         && blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_DM_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }

        if (blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_COMBINED_PROVISIONING) {
            return TFM_PLAT_ERR_SUCCESS;
        }
    }

    FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_INVALID_BLOB_PURPOSE);
    return TFM_PLAT_ERR_PROVISIONING_INVALID_BLOB_PURPOSE;
}

static inline bool blob_uses_ecdsa_signature( const struct rse_provisioning_message_blob_t *blob)
{
    return ((blob->metadata >> 28) & 0b11) == RSE_PROVISIONING_BLOB_SIGNATURE_ECDSA;
}

static inline bool blob_needs_code_data_decryption(
        const struct rse_provisioning_message_blob_t *blob)
{
    return ((blob->metadata >> 0) & 0b11) == RSE_PROVISIONING_BLOB_CODE_DATA_DECRYPTION_AES;
}

static inline bool blob_needs_secret_decryption(
        const struct rse_provisioning_message_blob_t *blob)
{
    return ((blob->metadata >> 2) & 0b11) == RSE_PROVISIONING_BLOB_SECRET_VALUES_DECRYPTION_AES;
}

static inline bool blob_is_personalized(const struct rse_provisioning_message_blob_t *blob)
{
    return (((blob->metadata >> 30) & 0b11) == RSE_PROVISIONING_BLOB_TYPE_PERSONALIZED);
}

static enum tfm_plat_err_t aes_setup_key(const struct rse_provisioning_message_blob_t *blob)
{
    enum lcm_error_t lcm_err;
    enum tfm_plat_err_t err;
    enum lcm_lcs_t lcs;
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
    }
}

static enum tfm_plat_err_t copy_auth_code_data(const struct rse_provisioning_message_blob_t *blob,
                                               void *code_output, size_t code_output_size,
                                               void *data_output, size_t data_output_size)
{
    if (blob->code_size > code_output_size) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_CODE_SIZE);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_CODE_SIZE;
    }

    if (blob->data_size > data_output_size) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_DATA_SIZE);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_DATA_SIZE;
    }

    memcpy(code_output, blob->code_and_data_and_secret_values, blob->code_size);
    cc3xx_lowlevel_aes_update_authed_data(code_output, blob->code_size);

    memcpy(data_output, blob->code_and_data_and_secret_values + blob->code_size, blob->data_size);
    cc3xx_lowlevel_aes_update_authed_data(data_output, blob->data_size);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t decrypt_code_data(const struct rse_provisioning_message_blob_t *blob,
                                             void *code_output, size_t code_output_size,
                                             void *data_output, size_t data_output_size)
{
    enum cc3xx_error cc_err;

    /* This catches if the buffer would overflow */
    cc3xx_lowlevel_aes_set_output_buffer(code_output, code_output_size);
    cc_err = cc3xx_lowlevel_aes_update(blob->code_and_data_and_secret_values,
                                   blob->code_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc3xx_lowlevel_aes_set_output_buffer(data_output, data_output_size);
    cc_err = cc3xx_lowlevel_aes_update(blob->code_and_data_and_secret_values + blob->code_size,
                                       blob->data_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t copy_auth_secret_values(const struct rse_provisioning_message_blob_t *blob,
                                                   void *values_output, size_t values_output_size)
{
    if (blob->secret_values_size > values_output_size) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_VALUES_SIZE);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_VALUES_SIZE;
    }

    memcpy(values_output, blob->code_and_data_and_secret_values + blob->code_size + blob->data_size,
           blob->secret_values_size);
    cc3xx_lowlevel_aes_update_authed_data(values_output, blob->secret_values_size);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t decrypt_secret_values(const struct rse_provisioning_message_blob_t *blob,
                                                   void *values_output, size_t values_output_size)
{
    enum cc3xx_error cc_err;

    cc3xx_lowlevel_aes_set_output_buffer(values_output, values_output_size);
    cc_err = cc3xx_lowlevel_aes_update(blob->code_and_data_and_secret_values
                                       + blob->code_size + blob->data_size,
                                       blob->secret_values_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t aes_generic_blob_operation(cc3xx_aes_mode_t mode,
                                                      const struct rse_provisioning_message_blob_t *blob,
                                                      void *code_output, size_t code_output_size,
                                                      void *data_output, size_t data_output_size,
                                                      void *values_output, size_t values_output_size)
{
    enum tfm_plat_err_t err;
    enum cc3xx_error cc_err;
    size_t actual_blob_size = sizeof(*blob) + blob->code_size + blob->data_size + blob->secret_values_size;
    size_t data_size_to_decrypt = 0;
    size_t data_size_to_auth = 0;
    uint32_t authed_header_offset = offsetof(struct rse_provisioning_message_blob_t, metadata);
    size_t authed_header_size = offsetof(struct rse_provisioning_message_blob_t, code_and_data_and_secret_values) - authed_header_offset;

    if (blob_needs_code_data_decryption(blob)) {
        data_size_to_decrypt += blob->code_size;
        data_size_to_decrypt += blob->data_size;
    }

    if (blob_needs_secret_decryption(blob)) {
        data_size_to_decrypt += blob->secret_values_size;
    }

    err = aes_setup_key(blob);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        ERROR("Provisioning key setup failed\n");
        return err;
    }

    cc_err = cc3xx_lowlevel_aes_init(CC3XX_AES_DIRECTION_DECRYPT, mode,
                                     (cc3xx_aes_key_id_t)RSE_KMU_SLOT_PROVISIONING_KEY, NULL,
                                     CC3XX_AES_KEYSIZE_256,
                                     (uint32_t *)blob->iv,
                                     sizeof(blob->iv));
    if (cc_err != CC3XX_ERR_SUCCESS) {
        ERROR("CC3XX setup failed\n");
        return (enum tfm_plat_err_t)cc_err;
    }

    if (blob->signature_size != AES_TAG_MAX_LEN) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_TAG_LEN);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_TAG_LEN;
    }

    data_size_to_auth = actual_blob_size - data_size_to_decrypt
                        - authed_header_offset;

    cc3xx_lowlevel_aes_set_tag_len(AES_TAG_MAX_LEN);
    cc3xx_lowlevel_aes_set_data_len(data_size_to_decrypt, data_size_to_auth);

    cc3xx_lowlevel_aes_update_authed_data(((uint8_t *)blob) + authed_header_offset,
                                          authed_header_size);

    /* If the values are decrypted by the blob but the code is decrypted here,
     * then the ordering must change so that we don't have an _update_auth_data
     * operation after an _update operation. Note that the actual ordering
     * within the blob should not be changed.
     */
    if (!blob_needs_secret_decryption(blob) && blob_needs_code_data_decryption(blob)) {
        err = copy_auth_secret_values(blob, values_output, values_output_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    if (blob_needs_code_data_decryption(blob)) {
        err = decrypt_code_data(blob,
                                code_output, code_output_size,
                                data_output, data_output_size);
    } else {
        err = copy_auth_code_data(blob,
                                  code_output, code_output_size,
                                  data_output, data_output_size);
    }
    if  (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (blob_needs_secret_decryption(blob)) {
        err = decrypt_secret_values(blob, values_output, values_output_size);
    } else if (!blob_needs_code_data_decryption(blob)) {
        err = copy_auth_secret_values(blob, values_output, values_output_size);
    }
    if  (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    cc_err = cc3xx_lowlevel_aes_finish((uint32_t *)blob->signature, NULL);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        ERROR("bundle decryption failed\n");
        while(1){}
        return (enum tfm_plat_err_t)cc_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t aes_decrypt_and_unpack_blob(const struct rse_provisioning_message_blob_t *blob,
                                                        void *code_output, size_t code_output_size,
                                                        void *data_output, size_t data_output_size,
                                                        void *values_output, size_t values_output_size)
{
    return aes_generic_blob_operation(CC3XX_AES_MODE_CTR, blob,
                                      code_output, code_output_size,
                                      data_output, data_output_size,
                                      values_output, values_output_size);
}

static enum tfm_plat_err_t aes_validate_and_unpack_blob(const struct rse_provisioning_message_blob_t *blob,
                                                        void *code_output, size_t code_output_size,
                                                        void *data_output, size_t data_output_size,
                                                        void *values_output, size_t values_output_size)
{
    return aes_generic_blob_operation(CC3XX_AES_MODE_CCM, blob,
                                      code_output, code_output_size,
                                      data_output, data_output_size,
                                      values_output, values_output_size);
}

static enum tfm_plat_err_t hash_blob(const struct rse_provisioning_message_blob_t *blob,
                                     void *code_output, size_t code_output_size,
                                     void *data_output, size_t data_output_size,
                                     void *values_output, size_t values_output_size,
                                     uint32_t *hash, size_t hash_len)
{
    enum cc3xx_error cc_err;
    uint32_t authed_header_offset = offsetof(struct rse_provisioning_message_blob_t, metadata);
    size_t authed_header_size = offsetof(struct rse_provisioning_message_blob_t, code_and_data_and_secret_values) - authed_header_offset;

    cc_err = cc3xx_lowlevel_hash_init(RSE_PROVISIONING_HASH_ALG);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc_err = cc3xx_lowlevel_hash_update(((uint8_t *)blob) + authed_header_offset,
                                        authed_header_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc_err = cc3xx_lowlevel_hash_update(code_output, blob->code_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc_err = cc3xx_lowlevel_hash_update(data_output, blob->data_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc_err = cc3xx_lowlevel_hash_update(values_output, blob->secret_values_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc_err = cc3xx_lowlevel_hash_update(values_output, blob->secret_values_size);
    if (cc_err != CC3XX_ERR_SUCCESS) {
        return (enum tfm_plat_err_t)cc_err;
    }

    cc3xx_lowlevel_hash_finish(hash, hash_len);

    return TFM_PLAT_ERR_SUCCESS;
}

static enum tfm_plat_err_t ecdsa_validate_and_unpack_blob(const struct rse_provisioning_message_blob_t *blob,
                                                          void *code_output, size_t code_output_size,
                                                          void *data_output, size_t data_output_size,
                                                          void *values_output, size_t values_output_size)
{
    enum tfm_plat_err_t err;
    cc3xx_err_t cc_err;
    uint32_t blob_hash[RSE_PROVISIONING_HASH_SIZE / sizeof(uint32_t)];
    uint32_t *public_key_x;
    uint32_t *public_key_y;
    size_t public_key_x_size;
    size_t public_key_y_size;
    size_t sig_point_len = blob->signature_size / 2;

    err = aes_decrypt_and_unpack_blob(blob,
                                      code_output, code_output_size,
                                      data_output, data_output_size,
                                      values_output, values_output_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = hash_blob(blob,
                    code_output, code_output_size,
                    data_output, data_output_size,
                    values_output, values_output_size,
                    blob_hash, sizeof(blob_hash));
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = provisioning_rotpk_get(&public_key_x, &public_key_x_size,
                                 &public_key_y, &public_key_y_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    cc_err = cc3xx_lowlevel_ecdsa_verify(RSE_PROVISIONING_CURVE,
                                         public_key_x, public_key_x_size,
                                         public_key_y, public_key_y_size,
                                         blob_hash, sizeof(blob_hash),
                                         (uint32_t *)blob->signature, sig_point_len,
                                         (uint32_t *)(blob->signature + sig_point_len), sig_point_len);
    return cc_err;
}


static enum tfm_plat_err_t validate_and_unpack_blob(const struct rse_provisioning_message_blob_t *blob,
                                                    size_t msg_size,
                                                    void *code_output, size_t code_output_size,
                                                    void *data_output, size_t data_output_size,
                                                    void *values_output, size_t values_output_size)
{
    size_t blob_payload_size = blob->code_size + blob->data_size + blob->secret_values_size;

    if (blob_payload_size > msg_size) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_SIZE);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_INVALID_SIZE;
    }

    if (blob->code_size == 0) {
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_BLOB_ZERO_CODE_SIZE);
        return TFM_PLAT_ERR_PROVISIONING_BLOB_ZERO_CODE_SIZE;
    }

    if (blob_uses_ecdsa_signature(blob)) {
#ifdef RSE_PROVISIONING_ENABLE_ECDSA_SIGNATURES
        return ecdsa_validate_and_unpack_blob(blob,
                                              code_output, code_output_size,
                                              data_output, data_output_size,
                                              values_output, values_output_size);
#else
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_ECDSA_SIGNATURE_NOT_SUPPORTED);
        return TFM_PLAT_ERR_PROVISIONING_ECDSA_SIGNATURE_NOT_SUPPORTED;
#endif
    } else {
#ifdef RSE_PROVISIONING_ENABLE_AES_SIGNATURES
        return aes_validate_and_unpack_blob(blob,
                                            code_output, code_output_size,
                                            data_output, data_output_size,
                                            values_output, values_output_size);
#else
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_AES_SIGNATURE_NOT_SUPPORTED);
        return TFM_PLAT_ERR_PROVISIONING_AES_SIGNATURE_NOT_SUPPORTED;
#endif
    }
}

static enum tfm_plat_err_t run_blob(void *code_ptr)
{
    enum tfm_plat_err_t err;

    INFO("Running blob\n");

    err = ((enum tfm_plat_err_t (*)(void))((uintptr_t)code_ptr | 0b1))();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t handle_provisioning_message_blob(const struct rse_provisioning_message_blob_t *blob,
                                                     size_t msg_size)
{
    enum tfm_plat_err_t err;
    enum lcm_lcs_t lcs;
    enum lcm_tp_mode_t tp_mode;
    enum lcm_error_t lcm_err;

    lcm_get_tp_mode(&LCM_DEV_S, &tp_mode);

    lcm_err = lcm_get_lcs(&LCM_DEV_S, &lcs);
    if (lcm_err != LCM_ERROR_NONE) {
        return (enum tfm_plat_err_t)lcm_err;
    }

    if ((blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING
      || blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_COMBINED_PROVISIONING)
     && tp_mode == LCM_TP_MODE_VIRGIN) {
        lcm_err = lcm_set_tp_mode(&LCM_DEV_S, LCM_TP_MODE_PCI);
        if (lcm_err != LCM_ERROR_NONE) {
            return (enum tfm_plat_err_t)lcm_err;
        }
        tfm_hal_system_reset();
    }

#if !(defined(RSE_CM_DEBUG_CLOSED) && defined(RSE_REQUIRE_AUTHENTICATION_FOR_TCI))
    if ((blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_CM_PROVISIONING
      || blob->purpose == RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_COMBINED_PROVISIONING)
     && tp_mode == LCM_TP_MODE_VIRGIN) {
        lcm_err = lcm_set_tp_mode(&LCM_DEV_S, LCM_TP_MODE_TCI);
        if (lcm_err != LCM_ERROR_NONE) {
            return (enum tfm_plat_err_t)lcm_err;
        }
        tfm_hal_system_reset();
    }
#endif

    err = is_blob_valid_for_lcs(blob, lcs, tp_mode);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = validate_and_unpack_blob(blob, msg_size,
                                   (void * )PROVISIONING_BUNDLE_CODE_START,
                                   PROVISIONING_BUNDLE_CODE_SIZE,
                                   (void * )PROVISIONING_BUNDLE_DATA_START,
                                   PROVISIONING_BUNDLE_DATA_SIZE,
                                   (void * )PROVISIONING_BUNDLE_VALUES_START,
                                   PROVISIONING_BUNDLE_VALUES_SIZE);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = run_blob((void *)PROVISIONING_BUNDLE_CODE_START);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t handle_provisioning_message_plain(const struct rse_provisioning_message_plain_t *plain,
                                                      size_t msg_size)
{
}

enum tfm_plat_err_t handle_provisioning_message_cert(const struct rse_provisioning_message_cert_t *cert,
                                                     size_t msg_size)
{
}

enum tfm_plat_err_t handle_provisioning_message(const struct rse_provisioning_message_t *msg,
                                                size_t msg_size)
{
    switch(msg->type) {
    case RSE_PROVISIONING_MESSAGE_TYPE_BLOB:
        return handle_provisioning_message_blob(&msg->blob, msg_size);
    case RSE_PROVISIONING_MESSAGE_TYPE_PLAIN_DATA:
        return handle_provisioning_message_plain(&msg->plain, msg_size);
    case RSE_PROVISIONING_MESSAGE_TYPE_CERTIFICATE:
        return handle_provisioning_message_cert(&msg->cert, msg_size);
    default:
        FATAL_ERR(TFM_PLAT_ERR_PROVISIONING_MESSAGE_INVALID_TYPE);
        return TFM_PLAT_ERR_PROVISIONING_MESSAGE_INVALID_TYPE;
    }
}
