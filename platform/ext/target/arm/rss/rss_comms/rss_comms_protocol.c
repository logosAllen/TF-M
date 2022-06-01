/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rss_comms_protocol.h"

#include "tfm_spm_log.h"
#include <string.h>

enum tfm_plat_err_t rss_protocol_deserialize_msg(struct client_request_t *req,
                                                 struct serialized_psa_msg_t *msg,
                                                 size_t msg_len)
{
    memset(req, 0, sizeof(struct client_request_t));

    if (msg_len < sizeof(msg->header)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    req->protocol_ver = msg->header.protocol_ver;
    req->seq_num = msg->header.seq_num;
    req->client_id = msg->header.client_id;

    switch (msg->header.protocol_ver) {
#ifdef RSS_MHU_PROTOCOL_V0_ENABLED
    case 0:
        SPMLOG_DBGMSG("[COMMS] Deserializing as v0 message\r\n");
        return rss_protocol_v0_deserialize_msg(req, &msg->msg.v0,
                                               msg_len - sizeof(struct serialized_rss_comms_header_t));
#endif
#ifdef RSS_MHU_PROTOCOL_V1_ENABLED
    case 1:
        SPMLOG_DBGMSG("[COMMS] Deserializing as v1 message\r\n");
        return rss_protocol_v1_deserialize_msg(req, &msg->msg.v1,
                                               msg_len - sizeof(struct serialized_rss_comms_header_t));
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }
}

enum tfm_plat_err_t rss_protocol_serialize_reply(struct client_request_t *req,
                                                 struct serialized_psa_reply_t *reply,
                                                 size_t *reply_size)
{
    enum tfm_plat_err_t err;

    memset(reply, 0, sizeof(struct serialized_psa_reply_t));

    reply->header.protocol_ver = req->protocol_ver;
    reply->header.seq_num = req->seq_num;
    reply->header.client_id = req->client_id;

    switch (reply->header.protocol_ver) {
#ifdef RSS_MHU_PROTOCOL_V0_ENABLED
    case 0:
        err = rss_protocol_v0_serialize_reply(req, &reply->reply.v0, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSS_MHU_PROTOCOL_V1_ENABLED
    case 1:
        err = rss_protocol_v1_serialize_reply(req, &reply->reply.v1, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *reply_size += sizeof(struct serialized_rss_comms_header_t);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rss_protocol_serialize_error(struct serialized_rss_comms_header_t *header,
                                                 psa_status_t error,
                                                 struct serialized_psa_reply_t *reply,
                                                 size_t *reply_size)
{
    enum tfm_plat_err_t err;

    memset(reply, 0, sizeof(struct serialized_psa_reply_t));
    memcpy(&reply->header, header, sizeof(struct serialized_rss_comms_header_t));

    switch (reply->header.protocol_ver) {
#ifdef RSS_MHU_PROTOCOL_V0_ENABLED
    case 0:
        err = rss_protocol_v0_serialize_error(error, &reply->reply.v0, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
#ifdef RSS_MHU_PROTOCOL_V1_ENABLED
    case 1:
        err = rss_protocol_v1_serialize_error(error, &reply->reply.v1, reply_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
        break;
#endif
    default:
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    *reply_size += sizeof(struct serialized_rss_comms_header_t);

    return TFM_PLAT_ERR_SUCCESS;
}
