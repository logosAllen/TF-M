/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "rse_comms_protocol_structured.h"

enum tfm_plat_err_t rse_protocol_structured_serialize_msg(struct rse_comms_msg_def_t *req,
                                                          struct rse_structured_msg_t *msg,
                                                          size_t *msg_size)
{
    struct rse_comms_structured_msg_def_t *structured_msg = &req->structured;

    if (structured_msg->size > RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    msg->size = structured_msg->size;
    memcpy(msg->payload, req->structured.payload, msg->size);

    *msg_size = sizeof(*msg) + msg->size;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_structured_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                            struct rse_structured_msg_t *msg)
{
    struct rse_comms_structured_msg_def_t *structured_msg = &req->structured;

    if (msg->size > RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    structured_msg->size = msg->size;
    memcpy(structured_msg->payload, msg->payload, structured_msg->size);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_structured_serialize_reply(struct rse_comms_msg_def_t *req,
                                                            struct rse_structured_reply_t *reply,
                                                            size_t *reply_size)
{
    struct rse_comms_structured_msg_def_t *structured_msg = &req->structured;

    if (structured_msg->size > RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    reply->size = structured_msg->size;
    memcpy(reply->payload, req->structured.payload, reply->size);

    *reply_size = sizeof(*reply) + reply->size;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_structured_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                              struct rse_structured_reply_t *reply)
{
    struct rse_comms_structured_msg_def_t *structured_msg = &req->structured;

    if (reply->size > RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    structured_msg->size = reply->size;
    memcpy(structured_msg->payload, reply->payload, structured_msg->size);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_structured_error(struct rse_comms_msg_def_t *req)
{
    /* Nothing internal to free */
    return TFM_PLAT_ERR_SUCCESS;
}
