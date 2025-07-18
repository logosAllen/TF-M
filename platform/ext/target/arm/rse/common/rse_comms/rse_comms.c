/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms.h"
#include "rse_comms_link_hal.h"
#include "rse_comms_protocol.h"

enum tfm_plat_err_t rse_comms_init(void)
{
    return rse_comms_hal_init();
}

static enum tfm_plat_err_t send_msg_reply(uint8_t remote_id, const uint8_t *msg, size_t msg_size)
{
    link_id_t link_id;

    link_id = rse_comms_hal_get_route(remote_id);
    if (link_id == 0) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return rse_comms_hal_send_message(link_id, msg, msg_size);
}

enum tfm_plat_err_t rse_comms_send_msg(const struct rse_msg_t *msg, size_t msg_size)
{
    return send_msg_reply(msg->header.receiver_id, (const uint8_t *)msg, msg_size);
}

enum tfm_plat_err_t rse_comms_send_reply(const struct rse_reply_t *reply, size_t reply_size)
{
    return send_msg_reply(reply->header.sender_id, (const uint8_t *)reply, reply_size);
}

enum tfm_plat_err_t rse_comms_wait_msg(uint8_t remote_id)
{
    link_id_t link_id;

    link_id = rse_comms_hal_get_route(remote_id);
    if (link_id == 0) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return rse_comms_hal_wait_message(link_id);
}

static enum tfm_plat_err_t receive_msg_reply(uint8_t remote_id, uint8_t *msg, size_t buffer_size,
                                             size_t *msg_size)
{
    link_id_t link_id;

    link_id = rse_comms_hal_get_route(remote_id);
    if (link_id == 0) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return rse_comms_hal_receive_message(link_id, msg, buffer_size, msg_size);
}

enum tfm_plat_err_t rse_comms_receive_msg(uint8_t remote_id, struct rse_msg_t *msg,
                                          size_t buffer_size, size_t *msg_size)
{
    return receive_msg_reply(remote_id, (uint8_t *)msg, buffer_size, msg_size);
}

enum tfm_plat_err_t rse_comms_receive_reply(uint8_t remote_id, struct rse_reply_t *reply,
                                            size_t buffer_size, size_t *reply_size)
{
    return receive_msg_reply(remote_id, (uint8_t *)reply, buffer_size, reply_size);
}
