/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_protocol_doorbell.h"

enum tfm_plat_err_t rse_protocol_doorbell_serialize_msg(struct rse_comms_msg_def_t *req,
                                                        struct rse_doorbell_msg_t *msg,
                                                        size_t *msg_size)
{
    msg->doorbell = req->doorbell.doorbell;

    *msg_size = sizeof(*msg);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_doorbell_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                          struct rse_doorbell_msg_t *msg)
{
    req->doorbell.doorbell = msg->doorbell;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_doorbell_serialize_reply(struct rse_comms_msg_def_t *req,
                                                          struct rse_doorbell_reply_t *reply,
                                                          size_t *reply_size)
{
    /* Nothing in reply */
    *reply_size = sizeof(*reply);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_doorbell_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                            struct rse_doorbell_reply_t *reply)
{
    /* Reply is empty */
    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_protocol_doorbell_error(struct rse_comms_msg_def_t *req)
{
    /* Nothing internal to free */
    return TFM_PLAT_ERR_SUCCESS;
}
