/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_PROVISIONING_MESSAGE_H__
#define __RSE_PROVISIONING_MESSAGE_H__

#include "rse_otp_layout.h"
#include "rse_provisioning_config.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum rse_provisioning_message_type_t {
    RSE_PROVISIONING_MESSAGE_TYPE_BLOB        = 0x1111B10B,
    RSE_PROVISIONING_MESSAGE_TYPE_CERTIFICATE = 0x2222CE57,
    RSE_PROVISIONING_MESSAGE_TYPE_PLAIN_DATA  = 0x3333DA7A,

    _RSE_PROVISIONING_MESSAGE_TYPE_MAX_VAL = UINT32_MAX,
};

enum rse_provisioning_reply_type_t {
    RSE_PROVISIONING_REPLY_TYPE_CERTIFICATE      = 0x2222CE57,
    RSE_PROVISIONING_REPLY_TYPE_CHIP_OUTPUT_DATA = 0x33330C0D,
    RSE_PROVISIONING_REPLY_TYPE_PLAIN_DATA       = 0x3333DA7A,

    _RSE_PROVISIONING_REPLY_TYPE_MAX_VAL = UINT32_MAX,
};

enum rse_provisioning_blob_purpose_t {
    RSE_PROVISIONING_MESSAGE_PURPOSE_CM_PROVISIONING            = 0x00010001,
    RSE_PROVISIONING_MESSAGE_PURPOSE_DM_PROVISIONING            = 0x00010002,
    RSE_PROVISIONING_MESSAGE_PURPOSE_COMBINED_PROVISIONING      = 0x00010003,
    RSE_PROVISIONING_MESSAGE_PURPOSE_SET_TCI_MODE_PERMANENTLY   = 0x00020001,
    RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_CM_PROVISIONING        = 0x00020002,
    RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_DM_PROVISIONING        = 0x00020003,
    RSE_PROVISIONING_MESSAGE_PURPOSE_TCI_COMBINED_PROVISIONING  = 0x00020004,
    RSE_PROVISIONING_MESSAGE_PURPOSE_ENABLE_DEBUG               = 0x00030001,
    RSE_PROVISIONING_MESSAGE_PURPOSE_ENTER_TCI_MODE_TEMPORARILY = 0x00030002,

    _RSE_PROVISIONING_MESSAGE_PURPOSE_MAX_VAL = UINT32_MAX,
};

enum rse_provisioning_blob_type_config_t {
    RSE_PROVISIONING_BLOB_TYPE_STATIC        = 0b00,
    RSE_PROVISIONING_BLOB_TYPE_PERSONALIZED  = 0b01,
};

enum rse_provisioning_blob_signature_config_t {
    RSE_PROVISIONING_BLOB_SIGNATURE_NONE  = 0b00,
    RSE_PROVISIONING_BLOB_SIGNATURE_CCM   = 0b01,
    RSE_PROVISIONING_BLOB_SIGNATURE_ECDSA = 0b10,
};

enum rse_provisioning_blob_code_and_data_decryption_config_t {
    RSE_PROVISIONING_BLOB_CODE_DATA_DECRYPTION_NONE = 0b00,
    RSE_PROVISIONING_BLOB_CODE_DATA_DECRYPTION_AES  = 0b01,
};

enum rse_provisioning_blob_secret_values_decryption_config_t {
    RSE_PROVISIONING_BLOB_SECRET_VALUES_DECRYPTION_AES     = 0b01,
    RSE_PROVISIONING_BLOB_SECRET_VALUES_DECRYPTION_BY_BLOB = 0b10,
};
struct __attribute__((__packed__)) rse_provisioning_message_blob_t {
    uint32_t signature_size;
    uint8_t signature[96];

    uint32_t metadata;
    enum rse_provisioning_blob_purpose_t purpose;

    uint32_t version;

    uint8_t iv[8];
    uint8_t soc_uid[8];
    uint8_t batch_id[4];

    uint32_t code_size;
    uint32_t data_size;
    uint32_t secret_values_size;

    uint8_t code_and_data_and_secret_values[];
};

struct __attribute__((__packed__)) rse_provisioning_message_plain_t {
    uint32_t plain_metadata;

    uint8_t data[];
};

struct __attribute__((__packed__)) rse_provisioning_message_cert_t {
    uint32_t cert_metadata;

    uint8_t data[];
};

struct __attribute__((__packed__)) rse_provisioning_message_t {
    struct __attribute__((__packed__)) {
        enum rse_provisioning_message_type_t type;
        uint32_t data_length;
    } header;

    union __attribute__((__packed__)) {
        struct rse_provisioning_message_blob_t blob;
        struct rse_provisioning_message_plain_t plain;
        struct rse_provisioning_message_cert_t cert;
    };
};

#ifdef __cplusplus
}
#endif

#endif /* __RSE_PROVISIONING_MESSAGE_H__ */
