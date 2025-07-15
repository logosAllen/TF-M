/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_DEFS_H__
#define __RSE_COMMS_DEFS_H__

#include <stdbool.h>
#include "cmsis_compiler.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Crptography
 */
enum rse_comms_cryptography_version {
    RSE_COMMS_CRYPTOGRAPHY_NONE = 0,
    RSE_COMMS_CRYPTOGRAPHY_SYMMETRIC_AEAD = 1,
};

enum rse_comms_cryptography_aead_mode_t {
    RSE_COMMS_CRYPTOGRAPHY_AEAD_MODE_AES256_CCM = 0,
    RSE_COMMS_CRYPTOGRAPHY_AEAD_MODE_AES256_GCM = 1,
    RSE_COMMS_CRYPTOGRAPHY_AEAD_MODE_SM4_CCM = 2,
    RSE_COMMS_CRYPTOGRAPHY_AEAD_MODE_SM4_GCM = 3,
    _RSE_COMMS_CRYPTOGRAPHY_AES256_AEAD_MODE_PAD = UINT32_MAX,
};

__PACKED_STRUCT rse_comms_cryptography_none_metadata_t {
    /* Cryptography none metadata is empty */
};

__PACKED_STRUCT rse_comms_cryptography_aead_metadata_t {
    enum rse_comms_cryptography_aead_mode_t mode;
    uint8_t iv[12];
    uint8_t tag[16];
};

/*
 * PSA embed
 */
__PACKED_STRUCT rse_psa_embed_msg_t {
    uint32_t psa_handle;
    uint32_t ctrl_param; /* type, in_len, out_len */
    uint16_t io_size[4];
    uint8_t payload[];
};

__PACKED_STRUCT rse_psa_embed_reply_t {
    uint16_t out_size[4];
    uint8_t payload[];
};

/*
 * PSA pointer access
 */
__PACKED_STRUCT rse_psa_pointer_access_msg_t {
    uint32_t psa_handle;
    uint32_t ctrl_param;
    uint32_t io_size[4];
    uint64_t host_ptrs[4];
};

__PACKED_STRUCT rse_psa_pointer_access_reply_t {
    uint32_t out_size[4];
};

/*
 * Doorbell message
 */
__PACKED_STRUCT rse_doorbell_msg_t {
    uint32_t doorbell;
};

__PACKED_STRUCT rse_doorbell_reply_t {
    /* Reply for doorbell is empty */
};

/*
 * Structured message
 */
__PACKED_STRUCT rse_structured_msg_t {
    uint32_t size;
    uint8_t payload[];
};

__PACKED_STRUCT rse_structured_reply_t {
    uint32_t size;
    uint8_t payload[];
};

/*
 * Payload unions
 */
__PACKED_UNION rse_comms_msg_payload_t {
    struct rse_psa_embed_msg_t psa_embed;
    struct rse_psa_pointer_access_msg_t psa_pointer_access;
    struct rse_doorbell_msg_t doorbell;
    struct rse_structured_msg_t structured;
};

__PACKED_UNION rse_comms_reply_payload_t {
    struct rse_psa_embed_reply_t psa_embed;
    struct rse_psa_pointer_access_reply_t psa_pointer_access;
    struct rse_doorbell_reply_t doorbell;
    struct rse_structured_reply_t structured;
};

/*
 * Protocol enum
 */
enum rse_comms_protcol_version_t {
    RSE_COMMS_PROTOCOL_PSA_EMBED = 0,
    RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS = 1,
    RSE_COMMS_PROTOCOL_DOORBELL = 2,
    RSE_COMMS_PROTOCOL_STRUCTURED = 3
};

/*
 * Header
 */
#define METADATA_CRYPTOGRAPHY_MODE_OFFSET   (6)
#define METADATA_CRYPTOGRAPHY_MODE_MASK     (0b11)
#define METADATA_USES_CLIENT_ID_OFFSET      (5)
#define METADATA_USES_CLIENT_ID_MASK        (0b1)
#define METADATA_PROTOCOL_VERSION_OFFSET    (0)
#define METADATA_PROTOCOL_VERSION_MASK      (0b11111)

#define GET_METADATA_FIELD(_field, _metadata) \
    (((_metadata) >> METADATA_ ## _field ## _OFFSET) & (METADATA_ ## _field ## _MASK))
#define SET_METADATA_FIELD(_field, _value) \
    (((_value) & METADATA_ ## _field ## _MASK) << (METADATA_ ## _field ## _OFFSET))
#define SET_ALL_METADATA_FIELDS(_protocol_ver, _uses_client_id, _crypto_mode) \
    (SET_METADATA_FIELD(PROTOCOL_VERSION, (_protocol_ver)) | \
    SET_METADATA_FIELD(USES_CLIENT_ID, (_uses_client_id)) | \
    SET_METADATA_FIELD(CRYPTOGRAPHY_MODE, (_crypto_mode)))

__PACKED_STRUCT rse_comms_header_t {
    /*
     * Metadata field consists of (in descending bit order):
     * - cryptography_mode : 2
     * - uses_client_id: 1
     * - protocol_version: 5
     */
    uint8_t metadata;
    uint8_t sender_id;
    uint8_t receiver_id;
    uint8_t seq_num;
};

/*
 * Whole message definition
 */
__PACKED_UNION rse_comms_msg_optional_client_id_payload_t {
    __PACKED_STRUCT {
        uint32_t client_id;
        union rse_comms_msg_payload_t payload;
    } client_id_used;
    __PACKED_STRUCT {
        union rse_comms_msg_payload_t payload;
    } client_id_not_used;
};

__PACKED_STRUCT rse_msg_t {
    struct rse_comms_header_t header;
    /* This doesn't seem a natural contruction, but it means that the reserved
    * space from the differing size of the cryptography metadata is moved to the
    * end of the data, which allows avoiding offset-based parsing
    */
    __PACKED_UNION {
        __PACKED_STRUCT {
            struct rse_comms_cryptography_none_metadata_t cryptography_metadata;
            union rse_comms_msg_optional_client_id_payload_t optional_client_id_payload;
        } cryptography_none;
        __PACKED_STRUCT {
            struct rse_comms_cryptography_aead_metadata_t cryptography_metadata;
            union rse_comms_msg_optional_client_id_payload_t optional_client_id_payload;
        } cryptography_aead;
    };
};

/*
 * Reply definition
 */
__PACKED_UNION rse_comms_reply_optional_client_id_payload_t {
    __PACKED_STRUCT {
        uint32_t client_id;
        int32_t status;
        union rse_comms_reply_payload_t payload;
    } client_id_used;
    __PACKED_STRUCT {
        int32_t status;
        union rse_comms_reply_payload_t payload;
    } client_id_not_used;
};

__PACKED_STRUCT rse_reply_t {
    struct rse_comms_header_t header;
    /* This doesn't seem a natural contruction, but it means that the reserved
    * space from the differing size of the cryptography metadata is moved to the
    * end of the data, which allows avoiding offset-based parsing
    */
    __PACKED_UNION {
        __PACKED_STRUCT {
            struct rse_comms_cryptography_none_metadata_t cryptography_metadata;
            union rse_comms_reply_optional_client_id_payload_t optional_client_id_payload;
        } cryptography_none;
        __PACKED_STRUCT {
            struct rse_comms_cryptography_aead_metadata_t cryptography_metadata;
            union rse_comms_reply_optional_client_id_payload_t optional_client_id_payload;
        } cryptography_aead;
    };
};

#define __RSE_COMMS_PAYLOAD_OFFSET(_struct_ver, _crypto_version, _uses_client_id)                  \
    ((_crypto_version) != RSE_COMMS_CRYPTOGRAPHY_NONE ?                                            \
         ((_uses_client_id) ?                                                                      \
              offsetof(_struct_ver,                                                                \
                       cryptography_aead.optional_client_id_payload.client_id_used.payload) :      \
              offsetof(_struct_ver,                                                                \
                       cryptography_aead.optional_client_id_payload.client_id_not_used.payload)) : \
         ((_uses_client_id) ?                                                                      \
              offsetof(_struct_ver,                                                                \
                       cryptography_none.optional_client_id_payload.client_id_used.payload) :      \
              offsetof(_struct_ver,                                                                \
                       cryptography_none.optional_client_id_payload.client_id_not_used.payload)))
#define __RSE_COMMS_PAYLOAD_SIZE(_payload_struct) (sizeof(_payload_struct))

#define RSE_COMMS_PROTOCOL_PSA_EMBED_MSG_SIZE(_crypto_version, _uses_client_id)       \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_msg_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_psa_embed_msg_t))
#define RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_MSG_SIZE(_crypto_version, _uses_client_id) \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_msg_t, _crypto_version, _uses_client_id) +    \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_psa_pointer_access_msg_t))
#define RSE_COMMS_PROTOCOL_DOORBELL_MSG_SIZE(_crypto_version, _uses_client_id)        \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_msg_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_doorbell_msg_t))
#define RSE_COMMS_PROTOCOL_STRUCTURED_MSG_SIZE(_crypto_version, _uses_client_id)      \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_msg_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_structured_msg_t))

#define RSE_COMMS_PROTOCOL_PSA_EMBED_REPLY_SIZE(_crypto_version, _uses_client_id)       \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_reply_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_psa_embed_reply_t))
#define RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_REPLY_SIZE(_crypto_version, _uses_client_id) \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_reply_t, _crypto_version, _uses_client_id) +    \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_psa_pointer_access_reply_t))
#define RSE_COMMS_PROTOCOL_DOORBELL_REPLY_SIZE(_crypto_version, _uses_client_id)        \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_reply_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_doorbell_reply_t))
#define RSE_COMMS_PROTOCOL_STRUCTURED_REPLY_SIZE(_crypto_version, _uses_client_id)      \
    (__RSE_COMMS_PAYLOAD_OFFSET(struct rse_reply_t, _crypto_version, _uses_client_id) + \
     __RSE_COMMS_PAYLOAD_SIZE(struct rse_structured_reply_t))

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_DEFS_H__ */
