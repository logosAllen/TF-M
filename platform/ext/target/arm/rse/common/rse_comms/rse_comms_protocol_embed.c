/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_protocol_embed.h"

#include <string.h>

#include "tfm_psa_call_pack.h"

enum tfm_plat_err_t rse_protocol_embed_serialize_msg(struct rse_comms_msg_def_t *req,
                                                     struct rse_psa_embed_msg_t *msg,
                                                     size_t *msg_size)
{
    /* TODO: Support sending PSA embedded messages */
    return TFM_PLAT_ERR_UNSUPPORTED;
}

enum tfm_plat_err_t rse_protocol_embed_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                       struct rse_psa_embed_msg_t *msg)
{
    uint32_t payload_size = 0;
    uint32_t i;
    struct rse_comms_psa_msg_def_t *psa_req = &req->psa;

    psa_req->in_len = PARAM_UNPACK_IN_LEN(msg->ctrl_param);
    psa_req->out_len = PARAM_UNPACK_OUT_LEN(msg->ctrl_param);
    psa_req->type = PARAM_UNPACK_TYPE(msg->ctrl_param);
    psa_req->handle = msg->psa_handle;

    /* Only support 4 iovecs */
    if (psa_req->in_len + psa_req->out_len > 4) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    /* Invecs */
    for (i = 0; i < psa_req->in_len; ++i) {
        psa_req->in_vec[i].base = psa_req->embed.param_copy_buf + payload_size;
        psa_req->in_vec[i].len = msg->io_size[i];
        payload_size += msg->io_size[i];
    }

    /* Check payload is not too big */
    if (payload_size > sizeof(psa_req->embed.param_copy_buf)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    /* Copy payload into the buffer */
    memcpy(psa_req->embed.param_copy_buf, msg->payload, payload_size);

    /* Outvecs */
    for (i = 0; i < psa_req->out_len; ++i) {
        psa_req->out_vec[i].base = psa_req->embed.param_copy_buf + payload_size;
        psa_req->out_vec[i].len = msg->io_size[psa_req->in_len + i];
        payload_size += msg->io_size[psa_req->in_len + i];
    }

    /* Check payload is not too big */
    if (payload_size > sizeof(psa_req->embed.param_copy_buf)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_embed_serialize_reply(struct rse_comms_msg_def_t *req,
                                                       struct rse_psa_embed_reply_t *reply,
                                                       size_t *reply_size)
{
    size_t payload_size = 0;
    size_t len;
    uint32_t i;
    struct rse_comms_psa_msg_def_t *psa_req = &req->psa;

    /* Outvecs */
    for (i = 0; i < psa_req->out_len; ++i) {
        len = psa_req->out_vec[i].len;

        if (payload_size + len > RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE) {
            return TFM_PLAT_ERR_UNSUPPORTED;
        }

        memcpy(reply->payload + payload_size, psa_req->out_vec[i].base, len);
        reply->out_size[i] = len;
        payload_size += len;
    }

    *reply_size = sizeof(*reply) + payload_size;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_embed_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                         struct rse_psa_embed_reply_t *reply)
{
    /* TODO: Support receiving PSA embedded messages */
    return TFM_PLAT_ERR_UNSUPPORTED;
}

enum tfm_plat_err_t rse_protocol_embed_error(struct rse_comms_msg_def_t *req)
{
    /* Nothing internal to free */
    return TFM_PLAT_ERR_SUCCESS;
}
