/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_protocol.h"
#include "rse_comms_protocol_embed.h"
#include "rse_comms_protocol_pointer_access.h"

#include <assert.h>
#include <string.h>

enum tfm_plat_err_t rse_protocol_deserialize_msg(struct client_request_t *req,
                                                 struct rse_msg_t *msg, size_t msg_len)
{
    union rse_comms_msg_id_extension_payload_t *id_extension_payload;
    union rse_comms_msg_payload_t *payload;

    if (msg_len < sizeof(msg->header)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    req->uses_cryptography = GET_METADATA_FIELD(USES_CRYPTOGRAPHY, msg->header.metadata);
    req->uses_id_extension = GET_METADATA_FIELD(USES_ID_EXTENSION, msg->header.metadata);
    req->protocol_ver = GET_METADATA_FIELD(PROTOCOL_VERSION, msg->header.metadata);
    req->sender_id = msg->header.sender_id;
    req->receiver_id = msg->header.receiver_id;
    req->seq_num = msg->header.seq_num;

    if (req->uses_cryptography) {
        id_extension_payload = &msg->cryptography_used.id_extension_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        id_extension_payload = &msg->cryptography_not_used.id_extension_payload;
    }

    if (req->uses_id_extension) {
        req->client_id = id_extension_payload->id_extension_used.client_id;
        payload = &id_extension_payload->id_extension_used.payload;
    } else {
        req->client_id = 0;
        payload = &id_extension_payload->id_extension_not_used.payload;
    }

    switch (req->protocol_ver) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        return rse_protocol_embed_deserialize_msg(req, &payload->psa_embed);
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        return rse_protocol_pointer_access_deserialize_msg(req, &payload->psa_pointer_access);
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

enum tfm_plat_err_t rse_protocol_serialize_reply(struct client_request_t *req,
                                                 struct rse_reply_t *reply, size_t *reply_size)
{
    enum tfm_plat_err_t err;
    union rse_comms_reply_id_extension_payload_t *id_extension_payload;
    union rse_comms_reply_payload_t *payload;

    /* Header same as original message */
    reply->header.metadata = SET_METADATA_FIELD(USES_CRYPTOGRAPHY, req->uses_cryptography);
    reply->header.metadata |= SET_METADATA_FIELD(PROTOCOL_VERSION, req->protocol_ver);
    reply->header.sender_id = req->sender_id;
    reply->header.receiver_id = req->receiver_id;
    reply->header.seq_num = req->seq_num;

    if (req->uses_cryptography) {
        id_extension_payload = &reply->cryptography_used.id_extension_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        id_extension_payload = &reply->cryptography_not_used.id_extension_payload;
    }

    if (req->uses_id_extension) {
        reply->header.metadata |= SET_METADATA_FIELD(USES_ID_EXTENSION, 1);
        payload = &id_extension_payload->id_extension_used.payload;
        id_extension_payload->id_extension_used.status = req->return_val;
        id_extension_payload->id_extension_used.client_id = req->client_id;
    } else {
        payload = &id_extension_payload->id_extension_not_used.payload;
        id_extension_payload->id_extension_not_used.status = req->return_val;
    }

    switch (req->protocol_ver) {
#ifdef RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_EMBED:
        err = rse_protocol_embed_serialize_reply(req, &payload->psa_embed, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        *reply_size = RSE_COMMS_PROTOCOL_PSA_EMBED_REPLY_SIZE(req->uses_cryptography,
                                                              req->uses_id_extension) -
                      sizeof(struct rse_psa_embed_reply_t) + *reply_size;
        break;
#endif /* RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED */
#ifdef RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_ENABLED
    case RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS:
        err = rse_protocol_pointer_access_serialize_reply(req, &payload->psa_pointer_access,
                                                          reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        *reply_size = RSE_COMMS_PROTOCOL_PSA_POINTER_ACCESS_REPLY_SIZE(req->uses_cryptography,
                                                                       req->uses_id_extension) -
                      sizeof(struct rse_psa_pointer_access_reply_t) + *reply_size;
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_serialize_error(struct client_request_t *req,
                                                 struct rse_comms_header_t *header, uint32_t error,
                                                 struct rse_reply_t *reply, size_t *reply_size)
{
    enum tfm_plat_err_t err;
    union rse_comms_reply_id_extension_payload_t *id_extension_payload;

    memcpy(&reply->header, header, sizeof(*header));

    if (GET_METADATA_FIELD(USES_CRYPTOGRAPHY, reply->header.metadata)) {
        id_extension_payload = &reply->cryptography_used.id_extension_payload;

        /* TODO: Cryptography currently unsupported */
        return TFM_PLAT_ERR_UNSUPPORTED;
    } else {
        id_extension_payload = &reply->cryptography_not_used.id_extension_payload;
    }

    if (GET_METADATA_FIELD(USES_ID_EXTENSION, reply->header.metadata)) {
        id_extension_payload->id_extension_used.status = error;
    } else {
        id_extension_payload->id_extension_not_used.status = error;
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
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *reply_size = sizeof(*reply);

    return TFM_PLAT_ERR_SUCCESS;
}
