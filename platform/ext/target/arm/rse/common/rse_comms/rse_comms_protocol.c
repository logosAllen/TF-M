/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_protocol.h"
#include "rse_comms_protocol_embed.h"
#include "rse_comms_protocol_pointer_access.h"
#include "rse_comms_link_hal.h"
#include "rse_comms_protocol_doorbell.h"
#include "rse_comms_protocol_structured.h"

#include <assert.h>
#include <string.h>

static enum tfm_plat_err_t serialize_header(struct rse_comms_msg_def_t *req,
                                            struct rse_comms_header_t *header, bool is_reply)
{
    enum tfm_plat_err_t err;
    uint8_t my_node_id;

    err = rse_comms_hal_get_my_node_id(&my_node_id);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    header->metadata = SET_METADATA_FIELD(CRYPTOGRAPHY_MODE, req->crypto_version);
    header->metadata |= SET_METADATA_FIELD(USES_CLIENT_ID, req->client_id);
    header->metadata |= SET_METADATA_FIELD(PROTOCOL_VERSION, req->protocol_version);

    if (is_reply) {
        header->receiver_id = my_node_id;
        header->sender_id = req->remote_id;
    } else {
        header->receiver_id = req->remote_id;
        header->sender_id = my_node_id;
    }

    header->seq_num = req->seq_num;

    return TFM_PLAT_ERR_SUCCESS;
}

static void deserialize_header(struct rse_comms_msg_def_t *req, struct rse_comms_header_t *header,
                               bool is_reply)
{
    req->crypto_version = GET_METADATA_FIELD(CRYPTOGRAPHY_MODE, header->metadata);
    req->uses_client_id = GET_METADATA_FIELD(USES_CLIENT_ID, header->metadata);
    req->protocol_version = GET_METADATA_FIELD(PROTOCOL_VERSION, header->metadata);

    if (is_reply) {
        req->remote_id = header->receiver_id;
    } else {
        req->remote_id = header->sender_id;
    }

    req->seq_num = header->seq_num;
}

enum tfm_plat_err_t rse_protocol_serialize_msg(struct rse_comms_msg_def_t *req,
                                               struct rse_msg_t *msg, size_t *msg_size)
{
    enum tfm_plat_err_t err;
    union rse_comms_msg_optional_client_id_payload_t *optional_client_id_payload;
    union rse_comms_msg_payload_t *payload;

    err = serialize_header(req, &msg->header, false);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (req->crypto_version != RSE_COMMS_CRYPTOGRAPHY_NONE) {
        optional_client_id_payload = &msg->cryptography_aead.optional_client_id_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        optional_client_id_payload = &msg->cryptography_none.optional_client_id_payload;
    }

    if (req->uses_client_id) {
        optional_client_id_payload->client_id_used.client_id = req->client_id;
        payload = &optional_client_id_payload->client_id_used.payload;
    } else {
        optional_client_id_payload->client_id_used.client_id = 0;
        payload = &optional_client_id_payload->client_id_not_used.payload;
    }

    switch (req->protocol_version) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        err = rse_protocol_embed_serialize_msg(req, &payload->psa_embed, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        err =
            rse_protocol_pointer_access_serialize_msg(req, &payload->psa_pointer_access, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
    case RSE_COMMS_PROTOCOL_DOORBELL:
        err = rse_protocol_doorbell_serialize_msg(req, &payload->doorbell, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
    case RSE_COMMS_PROTOCOL_STRUCTURED:
        err = rse_protocol_structured_serialize_msg(req, &payload->structured, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *msg_size += sizeof(*msg) - sizeof(*payload);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                 struct rse_msg_t *msg, size_t msg_len)
{
    union rse_comms_msg_optional_client_id_payload_t *optional_client_id_payload;
    union rse_comms_msg_payload_t *payload;

    if (msg_len < sizeof(msg->header)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    deserialize_header(req, &msg->header, false);

    if (req->crypto_version != RSE_COMMS_CRYPTOGRAPHY_NONE) {
        optional_client_id_payload = &msg->cryptography_aead.optional_client_id_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        optional_client_id_payload = &msg->cryptography_none.optional_client_id_payload;
    }

    if (req->uses_client_id) {
        req->client_id = optional_client_id_payload->client_id_used.client_id;
        payload = &optional_client_id_payload->client_id_used.payload;
    } else {
        req->client_id = 0;
        payload = &optional_client_id_payload->client_id_not_used.payload;
    }

    switch (req->protocol_version) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        return rse_protocol_embed_deserialize_msg(req, &payload->psa_embed);
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        return rse_protocol_pointer_access_deserialize_msg(req, &payload->psa_pointer_access);
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
    case RSE_COMMS_PROTOCOL_DOORBELL:
        return rse_protocol_doorbell_deserialize_msg(req, &payload->doorbell);
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
    case RSE_COMMS_PROTOCOL_STRUCTURED:
        return rse_protocol_structured_deserialize_msg(req, &payload->structured);
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

enum tfm_plat_err_t rse_protocol_serialize_reply(struct rse_comms_msg_def_t *req,
                                                 struct rse_reply_t *reply, size_t *reply_size)
{
    enum tfm_plat_err_t err;
    union rse_comms_reply_optional_client_id_payload_t *optional_client_id_payload;
    union rse_comms_reply_payload_t *payload;

    err = serialize_header(req, &reply->header, true);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    if (req->crypto_version != RSE_COMMS_CRYPTOGRAPHY_NONE) {
        optional_client_id_payload = &reply->cryptography_aead.optional_client_id_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        optional_client_id_payload = &reply->cryptography_none.optional_client_id_payload;
    }

    if (req->uses_client_id) {
        payload = &optional_client_id_payload->client_id_used.payload;
        optional_client_id_payload->client_id_used.status = req->return_val;
        optional_client_id_payload->client_id_used.client_id = req->client_id;
    } else {
        payload = &optional_client_id_payload->client_id_not_used.payload;
        optional_client_id_payload->client_id_not_used.status = req->return_val;
    }

    switch (req->protocol_version) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        err = rse_protocol_embed_serialize_reply(req, &payload->psa_embed, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        err = rse_protocol_pointer_access_serialize_reply(req, &payload->psa_pointer_access,
                                                          reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
    case RSE_COMMS_PROTOCOL_DOORBELL:
        err = rse_protocol_doorbell_serialize_reply(req, &payload->doorbell, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
    case RSE_COMMS_PROTOCOL_STRUCTURED:
        err = rse_protocol_structured_serialize_reply(req, &payload->structured, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *reply_size += sizeof(*reply) - sizeof(*payload);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                   struct rse_reply_t *reply, size_t reply_len)
{
    union rse_comms_reply_optional_client_id_payload_t *optional_client_id_payload;
    union rse_comms_reply_payload_t *payload;

    if (reply_len < sizeof(reply->header)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    deserialize_header(req, &reply->header, true);

    if (req->crypto_version != RSE_COMMS_CRYPTOGRAPHY_NONE) {
        optional_client_id_payload = &reply->cryptography_aead.optional_client_id_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        optional_client_id_payload = &reply->cryptography_none.optional_client_id_payload;
    }

    if (req->uses_client_id) {
        req->client_id = optional_client_id_payload->client_id_used.client_id;
        req->return_val = optional_client_id_payload->client_id_used.status;
        payload = &optional_client_id_payload->client_id_used.payload;
    } else {
        req->client_id = 0;
        req->return_val = optional_client_id_payload->client_id_not_used.status;
        payload = &optional_client_id_payload->client_id_not_used.payload;
    }

    switch (req->protocol_version) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        return rse_protocol_embed_deserialize_reply(req, &payload->psa_embed);
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        return rse_protocol_pointer_access_deserialize_reply(req, &payload->psa_pointer_access);
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
    case RSE_COMMS_PROTOCOL_DOORBELL:
        return rse_protocol_doorbell_deserialize_reply(req, &payload->doorbell);
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
    case RSE_COMMS_PROTOCOL_STRUCTURED:
        return rse_protocol_structured_deserialize_reply(req, &payload->structured);
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

enum tfm_plat_err_t rse_protocol_serialize_error(struct rse_comms_msg_def_t *req,
                                                 struct rse_comms_header_t *header, uint32_t error,
                                                 struct rse_reply_t *reply, size_t *reply_size)
{
    enum tfm_plat_err_t err;
    union rse_comms_reply_optional_client_id_payload_t *optional_client_id_payload;

    memcpy(&reply->header, header, sizeof(*header));

    if (GET_METADATA_FIELD(CRYPTOGRAPHY_MODE, reply->header.metadata) !=
        RSE_COMMS_CRYPTOGRAPHY_NONE) {
        optional_client_id_payload = &reply->cryptography_aead.optional_client_id_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        optional_client_id_payload = &reply->cryptography_none.optional_client_id_payload;
    }

    if (GET_METADATA_FIELD(USES_CLIENT_ID, reply->header.metadata)) {
        optional_client_id_payload->client_id_used.status = error;
    } else {
        optional_client_id_payload->client_id_not_used.status = error;
    }

    switch (GET_METADATA_FIELD(PROTOCOL_VERSION, reply->header.metadata)) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        err = rse_protocol_embed_error(req);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        err = rse_protocol_pointer_access_error(req);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_DOORBELL_ENABLED
    case RSE_COMMS_PROTOCOL_DOORBELL:
        err = rse_protocol_doorbell_error(req);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED
    case RSE_COMMS_PROTOCOL_STRUCTURED:
        err = rse_protocol_structured_error(req);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *reply_size = sizeof(*reply);

    return TFM_PLAT_ERR_SUCCESS;
}
