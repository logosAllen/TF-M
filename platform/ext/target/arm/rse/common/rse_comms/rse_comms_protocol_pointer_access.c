/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_comms_protocol_pointer_access.h"

#include "tfm_psa_call_pack.h"
#include "rse_comms_permissions_hal.h"
#include "rse_comms_link_hal.h"

enum tfm_plat_err_t rse_protocol_pointer_access_serialize_msg(
    struct rse_comms_msg_def_t *req, struct rse_psa_pointer_access_msg_t *msg, size_t *msg_size)
{
    /* TODO: Support sending PSA pointer access messages */
    return TFM_PLAT_ERR_UNSUPPORTED;
}

enum tfm_plat_err_t
rse_protocol_pointer_access_deserialize_msg(struct rse_comms_msg_def_t *req,
                                            struct rse_psa_pointer_access_msg_t *msg)
{
    enum tfm_plat_err_t err;
    uint32_t idx;
    void *mapped_host_ptr;
    uint8_t atu_region;
    void *mhu_sender_dev = (void *)rse_comms_hal_get_send_device(req->remote_id);
    struct rse_comms_psa_msg_def_t *psa_req = &req->psa;

    psa_req->in_len = PARAM_UNPACK_IN_LEN(msg->ctrl_param);
    psa_req->out_len = PARAM_UNPACK_OUT_LEN(msg->ctrl_param);
    psa_req->type = PARAM_UNPACK_TYPE(msg->ctrl_param);
    psa_req->handle = msg->psa_handle;

    /* Only support 4 iovecs */
    if (psa_req->in_len + psa_req->out_len > PSA_MAX_IOVEC) {
        return TFM_PLAT_ERR_UNSUPPORTED;
    }

    /* Invecs */
    for (idx = 0; idx < psa_req->in_len; idx++) {
        err = comms_permissions_memory_check(mhu_sender_dev, msg->host_ptrs[idx], msg->io_size[idx],
                                             false);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_alloc_region(msg->host_ptrs[idx], msg->io_size[idx], &atu_region);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_add_region_to_set(&psa_req->pointer_access.atu_regions, atu_region);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_get_rse_ptr_from_host_addr(atu_region,
                                                   msg->host_ptrs[idx],
                                                   &mapped_host_ptr);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        psa_req->in_vec[idx].base = mapped_host_ptr;
        psa_req->in_vec[idx].len = msg->io_size[idx];
    }

    /* Outvecs */
    for (idx = 0; idx < psa_req->out_len; idx++) {
        err = comms_permissions_memory_check(mhu_sender_dev, msg->host_ptrs[idx + psa_req->in_len],
                                             msg->io_size[idx + psa_req->in_len], true);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_alloc_region(msg->host_ptrs[idx + psa_req->in_len],
                                     msg->io_size[idx + psa_req->in_len], &atu_region);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_add_region_to_set(&psa_req->pointer_access.atu_regions, atu_region);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        err = comms_atu_get_rse_ptr_from_host_addr(
            atu_region, msg->host_ptrs[idx + psa_req->in_len], &mapped_host_ptr);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return err;
        }

        psa_req->out_vec[idx].base = mapped_host_ptr;
        psa_req->out_vec[idx].len = msg->io_size[idx + psa_req->in_len];
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t
rse_protocol_pointer_access_serialize_reply(struct rse_comms_msg_def_t *req,
                                            struct rse_psa_pointer_access_reply_t *reply,
                                            size_t *reply_size)
{
    uint32_t idx;
    struct rse_comms_psa_msg_def_t *psa_req = &req->psa;

    /* Outvecs */
    for (idx = 0; idx < psa_req->out_len; idx++) {
        reply->out_size[idx] = psa_req->out_vec[idx].len;
    }

    *reply_size = sizeof(*reply);
    comms_atu_free_regions(psa_req->pointer_access.atu_regions);

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t
rse_protocol_pointer_access_deserialize_reply(struct rse_comms_msg_def_t *req,
                                              struct rse_psa_pointer_access_reply_t *reply)
{
    /* TODO: Support receiving PSA pointer access messages */
    return TFM_PLAT_ERR_UNSUPPORTED;
}

enum tfm_plat_err_t rse_protocol_pointer_access_error(struct rse_comms_msg_def_t *req)
{
    struct rse_comms_psa_msg_def_t *psa_req = &req->psa;

    if (req != NULL) {
        comms_atu_free_regions(psa_req->pointer_access.atu_regions);
    }

    return TFM_PLAT_ERR_SUCCESS;
}
