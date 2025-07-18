/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms.h"
#include "rse_comms_link_hal.h"
#include "rse_comms_protocol.h"

/*
 * We can avoid accocating two large buffers as will only receive/send one message at a time. Define the
 * buffer size to the largest possible message size
 */
#if defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED) && \
    defined(RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED)
#define RSE_COMMS_MAX_SIZE_PAYLOAD                                                      \
    ((RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) > (RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE) ? \
         (RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE) :                                      \
         (RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE))
#elif defined(RSE_COMMS_PROTOCOL_PSA_EMBED_ENABLED)
#define RSE_COMMS_MAX_SIZE_PAYLOAD (RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE)
#elif defined(RSE_COMMS_PROTOCOL_STRUCTURED_MSG_ENABLED)
#define RSE_COMMS_MAX_SIZE_PAYLOAD (RSE_COMMS_STRUCTURED_PAYLOAD_MAX_SIZE)
#else
#define RSE_COMMS_MAX_SIZE_PAYLOAD (0)
#endif

#define RSE_COMMS_MAX_SIZE_WITHOUT_PAYLOAD                                              \
    (sizeof(struct rse_msg_t) > sizeof(struct rse_reply_t) ? sizeof(struct rse_msg_t) : \
                                                             sizeof(struct rse_reply_t))

static __ALIGNED(4) uint8_t msg_buf[RSE_COMMS_MAX_SIZE_PAYLOAD + RSE_COMMS_MAX_SIZE_WITHOUT_PAYLOAD];

enum tfm_plat_err_t rse_comms_init(void)
{
    return rse_comms_hal_init();
}

enum tfm_plat_err_t rse_comms_send_msg(struct rse_comms_msg_def_t *msg)
{
    enum tfm_plat_err_t err;
    link_id_t link_id;
    size_t msg_size;

    if (msg->is_reply) {
        err = rse_protocol_serialize_reply(msg, (struct rse_reply_t *)msg_buf, &msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    } else {
        err = rse_protocol_serialize_msg(msg, (struct rse_msg_t *)msg_buf, &msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }
    }

    link_id = rse_comms_hal_get_route(msg->remote_id);
    if (link_id == 0) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    return rse_comms_hal_send_message(link_id, msg_buf, msg_size);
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

static enum tfm_plat_err_t handle_receive_error(link_id_t link_id, struct rse_comms_msg_def_t *msg,
                                                uint32_t error)
{
    enum tfm_plat_err_t err;
    /* Copy the message header so that we can safely reuse the buffer to send the reply */
    struct rse_comms_header_t header = ((struct rse_msg_t *)msg_buf)->header;
    size_t reply_size;

    err = rse_protocol_serialize_error(msg, &header, error, (struct rse_reply_t *)msg_buf,
                                       &reply_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return rse_comms_hal_send_message(link_id, msg_buf, reply_size);
}

enum tfm_plat_err_t rse_comms_receive_msg(uint8_t remote_id, struct rse_comms_msg_def_t *msg)
{
    link_id_t link_id;
    enum tfm_plat_err_t err;
    size_t msg_size;
    node_id_t my_node_id;

    link_id = rse_comms_hal_get_route(remote_id);
    if (link_id == 0) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    err = rse_comms_hal_get_my_node_id(&my_node_id);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = rse_comms_hal_receive_message(link_id, msg_buf, sizeof(msg_buf), &msg_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        /* No way to reply with error code as we did not even get the message */
        return err;
    }

    /* Header of msg and reply must be the same */
    if (((struct rse_comms_header_t *)msg_buf)->sender_id == my_node_id) {
        /* This is a reply */
        msg->is_reply = true;
        err = rse_protocol_deserialize_reply(msg, (struct rse_reply_t *)msg_buf, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            /* Just drop the reply here, no need for response */
            return err;
        }
    } else {
        /*
         * This is a new message
         * TODO: As we currently do not support forwarding, we should be receiver
         */
        if (((struct rse_comms_header_t *)msg_buf)->receiver_id != my_node_id) {
            return TFM_PLAT_ERR_UNSUPPORTED;
        }
        msg->is_reply = false;
        err = rse_protocol_deserialize_msg(msg, (struct rse_msg_t *)msg_buf, msg_size);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            handle_receive_error(link_id, msg, err);
            return err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}
