/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_runtime_hal.h"

#include "rse_comms_client_request.h"
#include "rse_comms.h"
#include "rse_comms_queue.h"
#include "mhu.h"
#include "tfm_hal_device_header.h"
#include "device_definition.h"
#include "tfm_peripherals_def.h"
#include "tfm_log_unpriv.h"
#include "tfm_pools.h"
#include "rse_comms_protocol.h"
#include <string.h>

/* Declared statically to avoid using huge amounts of stack space. Maybe revisit
 * if functions not being reentrant becomes a problem.
 */
static __ALIGNED(4) uint8_t rse_comms_buf[(sizeof(struct rse_msg_t) > sizeof(struct rse_reply_t) ?
                                               sizeof(struct rse_msg_t) :
                                               sizeof(struct rse_reply_t)) +
                                          RSE_COMMS_PSA_EMBED_PAYLOAD_MAX_SIZE];

TFM_POOL_DECLARE(req_pool, sizeof(struct client_request_t),
                 RSE_COMMS_MAX_CONCURRENT_REQ);

static enum tfm_plat_err_t handle_receive_error(void *mhu_sender_dev,
                                                struct client_request_t *req, uint32_t error)
{
    enum mhu_error_t mhu_err;
    enum tfm_plat_err_t err;
    /* Stash header so that we can re-use the buffer for the reply */
    struct rse_comms_header_t header = ((struct rse_msg_t *)rse_comms_buf)->header;
    size_t reply_size;

    err = rse_protocol_serialize_error(req, &header, error, (struct rse_reply_t *)rse_comms_buf,
                                       &reply_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    mhu_err = mhu_send_data(mhu_sender_dev, rse_comms_buf, reply_size);
    if (mhu_err != MHU_ERR_NONE) {
        return (enum tfm_plat_err_t)mhu_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t tfm_multi_core_hal_receive(void *mhu_receiver_dev,
                                               void *mhu_sender_dev,
                                               uint32_t source)
{
    enum mhu_error_t mhu_err;
    enum tfm_plat_err_t err;
    size_t msg_len = sizeof(rse_comms_buf);

    memset(&rse_comms_buf, 0, sizeof(rse_comms_buf));

    /* Receive complete message */
    mhu_err = mhu_receive_data(mhu_receiver_dev, (uint8_t *)rse_comms_buf, &msg_len);

    /* Clear the pending interrupt for this MHU. This prevents the mailbox
     * interrupt handler from being called without the next request arriving
     * through the mailbox
     */
    NVIC_ClearPendingIRQ(source);

    if (mhu_err != MHU_ERR_NONE) {
        /* Can't respond, since we don't know anything about the message */
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    struct client_request_t *req = tfm_pool_alloc(req_pool);
    if (!req) {
        /* No free capacity, drop message */
        err = TFM_PLAT_ERR_SYSTEM_ERR;
        goto out_return_err;
    }
    memset(req, 0, sizeof(struct client_request_t));

    /* Record the MHU sender device to be used for the reply */
    req->mhu_sender_dev = mhu_sender_dev;

    err = rse_protocol_deserialize_msg(req, (struct rse_msg_t *)rse_comms_buf, msg_len);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        /* Deserialisation failed, drop message */
        goto out_return_err;
    }

    if (queue_enqueue(req) != 0) {
        /* No queue capacity, drop message */
        err = TFM_PLAT_ERR_SYSTEM_ERR;
        goto out_return_err;
    }

    /* Message successfully received */
    return TFM_PLAT_ERR_SUCCESS;

out_return_err:
    /* Attempt to respond with a failure message */
    err = handle_receive_error(mhu_sender_dev, req, PSA_ERROR_CONNECTION_BUSY);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        ERROR_UNPRIV_RAW("[COMMS] Cannot send failure message: %i\n", err);
    }

    if (req) {
        tfm_pool_free(req_pool, req);
    }

    return err;
}

enum tfm_plat_err_t tfm_multi_core_hal_reply(struct client_request_t *req)
{
    enum tfm_plat_err_t err;
    size_t reply_size;

    /* This function is called by the mailbox partition with Thread priority, so
     * MHU interrupts must be disabled to prevent concurrent accesses by
     * tfm_multi_core_hal_receive().
     */
    NVIC_DisableIRQ(MAILBOX_IRQ);

    if (!is_valid_chunk_data_in_pool(req_pool, (uint8_t *)req)) {
        err = TFM_PLAT_ERR_SYSTEM_ERR;
        goto out;
    }

    err = rse_protocol_serialize_reply(req, (struct rse_reply_t *)rse_comms_buf, &reply_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        VERBOSE_UNPRIV_RAW("[COMMS] Serialize reply failed: %i\n", err);
        goto out_free_req;
    }

    err = rse_comms_send_reply((struct rse_reply_t *)rse_comms_buf, reply_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        VERBOSE_UNPRIV_RAW("[COMMS] MHU send failed: %i\n", err);
        err = TFM_PLAT_ERR_SYSTEM_ERR;
        goto out_free_req;
    }

    VERBOSE_UNPRIV_RAW("[COMMS] Sent reply\n");

out_free_req:
    tfm_pool_free(req_pool, req);
out:
    NVIC_EnableIRQ(MAILBOX_IRQ);
    return err;
}

enum tfm_plat_err_t tfm_multi_core_hal_init(void)
{
    int32_t spm_err;
    enum tfm_plat_err_t plat_err;

    spm_err = tfm_pool_init(req_pool, POOL_BUFFER_SIZE(req_pool),
                            sizeof(struct client_request_t),
                            RSE_COMMS_MAX_CONCURRENT_REQ);
    if (spm_err) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    plat_err = rse_comms_init();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    VERBOSE_UNPRIV_RAW("[COMMS] RSE comms initialized successfully\n");

    return TFM_PLAT_ERR_SUCCESS;
}
