/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <stdbool.h>
#include "tfm_fwu_req_mngr.h"
#include "tfm_fwu.h"
#include "psa/update.h"
#include "service_api.h"
#include "tfm_api.h"

#ifdef TFM_PSA_API
#include "psa/service.h"
#include "psa_manifest/tfm_firmware_update.h"
#include "tfm_memory_utils.h"
#endif

typedef struct tfm_fwu_ctx_s {
    psa_image_id_t image_id;
    uint8_t image_state;
    bool initialized;
} tfm_fwu_ctx_t;

/**
 * \brief The context of FWU service.
 */
static tfm_fwu_ctx_t fwu_ctx;

#ifndef TFM_PSA_API
psa_status_t tfm_fwu_write_req(psa_invec *in_vec, size_t in_len,
                               psa_outvec *out_vec, size_t out_len)
{
    psa_image_id_t image_id;
    size_t block_offset;
    uint8_t * p_data;
    size_t data_length;
    bool accept_new_image = false;
    psa_status_t status = PSA_SUCCESS;

    (void)out_vec;

    /* Check input parameters. */
    if (in_vec[0].len != sizeof(image_id) ||
        in_vec[1].len != sizeof(block_offset)) {
        /* The size of one of the arguments is incorrect */
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    p_data = (uint8_t * const)in_vec[2].base;

    if (p_data == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    block_offset = *((size_t *)in_vec[1].base);
    data_length = in_vec[2].len;
    image_id = *((psa_image_id_t *)in_vec[0].base);

    if (!fwu_ctx.initialized) {
        status = tfm_internal_fwu_initialize(image_id);
        if (status == PSA_SUCCESS) {
            accept_new_image = true;
        }
    } else {
        if (fwu_ctx.image_id != image_id) {
            accept_new_image = true;
        } else {
            if ((fwu_ctx.image_state == PSA_IMAGE_CANDIDATE) ||
                (fwu_ctx.image_state == PSA_IMAGE_REJECTED)) {
                accept_new_image = true;
            } else {
                status = PSA_ERROR_CURRENTLY_INSTALLING;
            }
        }
    }

    if (accept_new_image) {
        fwu_ctx.image_state = PSA_IMAGE_CANDIDATE;
        fwu_ctx.image_id = image_id;
        fwu_ctx.initialized = true;
    } else {
        return status;
    }

    return tfm_internal_fwu_write(image_id,
                                  block_offset,
                                  p_data,
                                  data_length);
}

psa_status_t tfm_fwu_install_req(psa_invec *in_vec, size_t in_len,
                                 psa_outvec *out_vec, size_t out_len)
{
    psa_image_id_t image_id;
    psa_image_id_t * dependency_id;
    psa_image_version_t * dependency_version;
    psa_status_t status;

    /* Check input/output parameters. */
    if (in_vec[0].len != sizeof(image_id) ||
        out_vec[0].len != sizeof(*dependency_id) ||
        out_vec[1].len != sizeof(*dependency_version)) {
        /* The size of one of the arguments is incorrect. */
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    image_id = *((psa_image_id_t *)in_vec[0].base);
    dependency_id = out_vec[0].base;
    dependency_version = out_vec[1].base;

    if ((fwu_ctx.image_id != image_id) ||
       (fwu_ctx.image_state != PSA_IMAGE_CANDIDATE)) {
        return PSA_ERROR_INVALID_ARGUMENT;
    } else {
        status = tfm_internal_fwu_install(image_id,
                                        dependency_id,
                                        dependency_version);
        if (status == PSA_SUCCESS ) {
            fwu_ctx.image_state = PSA_IMAGE_INSTALLED;
        } else if (status == PSA_SUCCESS_REBOOT) {
            fwu_ctx.image_state = PSA_IMAGE_REBOOT_NEEDED;
        } else {
            fwu_ctx.image_state = PSA_IMAGE_REJECTED;
        }

        return status;
    }
}

psa_status_t tfm_fwu_query_req(psa_invec *in_vec, size_t in_len,
                               psa_outvec *out_vec, size_t out_len)
{
    psa_image_id_t image_id;
    psa_image_info_t * info_p;
    psa_status_t result = 0;

    if ((in_vec[0].len != sizeof(image_id)) ||
       (out_vec[0].len != sizeof(*info_p))) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    image_id = *((psa_image_id_t *)in_vec[0].base);
    info_p = (psa_image_info_t *)out_vec[0].base;
    result = tfm_internal_fwu_query(image_id, info_p);
    if (result == PSA_SUCCESS) {
        /* Fill the image state if the query image is not the running image. */
        if (info_p->state == PSA_IMAGE_UNDEFINED) {
            if (fwu_ctx.initialized && (fwu_ctx.image_id == image_id)) {
                    /* The queried image is the currently updating image. */
                    info_p->state = fwu_ctx.image_state;
            }
        }
    }

    return result;
}

psa_status_t tfm_fwu_request_reboot_req(psa_invec *in_vec, size_t in_len,
                               psa_outvec *out_vec, size_t out_len)
{
    (void)in_vec;
    (void)out_vec;
    (void)in_len;
    (void)out_len;

    tfm_internal_fwu_request_reboot();

    /* If it goes here, then the reboot fails. */
    return PSA_ERROR_SERVICE_FAILURE;
}

psa_status_t tfm_fwu_accept_req(psa_invec *in_vec, size_t in_len,
                               psa_outvec *out_vec, size_t out_len)
{
    (void)in_vec;
    (void)out_vec;
    (void)in_len;
    (void)out_len;

    psa_status_t result;

    /* The accept should after a reboot, so the image state should be
     * INVALID.
     */
    if(fwu_ctx.image_state != PSA_IMAGE_UNDEFINED) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    result = tfm_internal_fwu_accept();
    if(result == PSA_SUCCESS) {
        fwu_ctx.image_state = PSA_IMAGE_INSTALLED;
    }

    return result;
}

/* Abort the currently running FWU. */
psa_status_t tfm_fwu_abort_req(psa_invec *in_vec, size_t in_len,
                               psa_outvec *out_vec, size_t out_len)
{
    psa_image_id_t image_id;

    (void)out_vec;

    if (in_vec[0].len != sizeof(image_id)) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    image_id = *((psa_image_id_t *)in_vec[0].base);
    if (((fwu_ctx.image_state == PSA_IMAGE_CANDIDATE) ||
        (fwu_ctx.image_state == PSA_IMAGE_REBOOT_NEEDED) ||
        (fwu_ctx.image_state == PSA_IMAGE_REJECTED)) &&
        (fwu_ctx.image_id == image_id)) {
        fwu_ctx.image_state = PSA_IMAGE_UNDEFINED;
        fwu_ctx.image_id = TFM_FWU_INVALID_IMAGE_ID;
        fwu_ctx.initialized = false;
        return tfm_internal_fwu_abort(image_id);
    } else {
        /* No image with the provided UUID is currently being installed. */
        return PSA_ERROR_INVALID_ARGUMENT;
    }
}
#else
typedef psa_status_t (*fwu_func_t)(void);
static psa_msg_t msg;

static psa_status_t tfm_fwu_write_ipc(void)
{
    psa_image_id_t image_id;
    size_t block_offset;
    size_t data_length, num;
    int error;
    bool accept_new_image = false;
    psa_status_t status = PSA_SUCCESS;
    uint8_t data_block[PSA_FWU_MAX_BLOCK_SIZE];

    /* Check input parameters. */
    if (msg.in_size[0] != sizeof(image_id) ||
        msg.in_size[1] != sizeof(block_offset)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    num = psa_read(msg.handle, 0, &image_id, sizeof(image_id));
    if (num != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    num = psa_read(msg.handle, 1, &block_offset, sizeof(block_offset));
    if (num != sizeof(block_offset)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    tfm_memset(data_block, 0, sizeof(data_block));
    data_length = msg.in_size[2];
    num = psa_read(msg.handle, 2, data_block, data_length);
    if (num != data_length) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    if (!fwu_ctx.initialized) {
        error = tfm_internal_fwu_initialize(image_id);
        if (error == 0) {
            accept_new_image = true;
        } else if (error < 0) {
            status = PSA_ERROR_INVALID_ARGUMENT;
        } else {
            status = PSA_ERROR_STORAGE_FAILURE;
        }
    } else {
        if (fwu_ctx.image_id != image_id) {
            accept_new_image = true;
        } else {
            if ((fwu_ctx.image_state == PSA_IMAGE_CANDIDATE) ||
                (fwu_ctx.image_state == PSA_IMAGE_REJECTED)) {
                accept_new_image = true;
            } else {
                status = PSA_ERROR_CURRENTLY_INSTALLING;
            }
        }
    }

    if (accept_new_image) {
        fwu_ctx.image_state = PSA_IMAGE_CANDIDATE;
        fwu_ctx.image_id = image_id;
        fwu_ctx.initialized = true;
    } else {
        return status;
    }

    return tfm_internal_fwu_write(image_id,
                                  block_offset,
                                  data_block,
                                  data_length);
}

static psa_status_t tfm_fwu_install_ipc(void)
{
    psa_image_id_t image_id;
    psa_image_id_t dependency_id;
    psa_image_version_t dependency_version;
    size_t num;
    psa_status_t status;

    /* Check input parameters. */
    if (msg.in_size[0] != sizeof(image_id) ||
        msg.out_size[0] != sizeof(dependency_id) ||
        msg.out_size[1] != sizeof(dependency_version)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    num = psa_read(msg.handle, 0, &image_id, sizeof(image_id));
    if (num != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    if ((fwu_ctx.image_id != image_id) ||
       (fwu_ctx.image_state != PSA_IMAGE_CANDIDATE)) {
        return PSA_ERROR_INVALID_ARGUMENT;
    } else {
        status = tfm_internal_fwu_install(image_id,
                                          &dependency_id,
                                          &dependency_version);
        if (status == PSA_SUCCESS ) {
            fwu_ctx.image_state = PSA_IMAGE_INSTALLED;
        } else if (status == PSA_SUCCESS_REBOOT) {
            fwu_ctx.image_state = PSA_IMAGE_REBOOT_NEEDED;
        } else if (status == PSA_ERROR_DEPENDENCY_NEEDED) {
            psa_write(msg.handle, 0, &dependency_id, sizeof(dependency_id));
            psa_write(msg.handle, 1, &dependency_version,
                      sizeof(dependency_version));
            fwu_ctx.image_state = PSA_IMAGE_REJECTED;
        } else {
            fwu_ctx.image_state = PSA_IMAGE_REJECTED;
        }

        return status;
    }
}

static psa_status_t tfm_fwu_query_ipc(void)
{
    psa_image_id_t image_id;
    size_t num;
    psa_image_info_t info;
    psa_status_t result;

    /* Check input parameters. */
    if (msg.in_size[0] != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }
    num = psa_read(msg.handle, 0, &image_id, sizeof(image_id));
    if (num != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }
    result = tfm_internal_fwu_query(image_id, &info);
    if (result == PSA_SUCCESS) {
        /* Fill the image state if the query image is not the running image. */
        if (info.state == PSA_IMAGE_UNDEFINED) {
            if (fwu_ctx.initialized && (fwu_ctx.image_id == image_id)) {
                /* The queried image is the currently updating image. */
                info.state = fwu_ctx.image_state;
            }
        }

        psa_write(msg.handle, 0, &info, sizeof(info));
    }

    return result;
}

static psa_status_t tfm_fwu_request_reboot_ipc(void)
{
    tfm_internal_fwu_request_reboot();

    return PSA_SUCCESS;
}

static psa_status_t tfm_fwu_accept_ipc(void)
{
    psa_status_t result;

    /* The accept should after a reboot, so the image state should be
     * INVALID.
     */
    if(fwu_ctx.image_state != PSA_IMAGE_UNDEFINED) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    result = tfm_internal_fwu_accept();
    if(result == PSA_SUCCESS) {
        fwu_ctx.image_state = PSA_IMAGE_INSTALLED;
    }

    return result;
}

static psa_status_t tfm_fwu_abort_ipc(void)
{
    psa_image_id_t image_id;
    size_t num;

    if (msg.in_size[0] != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    num = psa_read(msg.handle, 0, &image_id, sizeof(image_id));
    if (num != sizeof(image_id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    if (((fwu_ctx.image_state == PSA_IMAGE_CANDIDATE) ||
        (fwu_ctx.image_state == PSA_IMAGE_REBOOT_NEEDED) ||
        (fwu_ctx.image_state == PSA_IMAGE_REJECTED)) &&
        (fwu_ctx.image_id == image_id)) {
        fwu_ctx.image_state = PSA_IMAGE_UNDEFINED;
        fwu_ctx.image_id = TFM_FWU_INVALID_IMAGE_ID;
        fwu_ctx.initialized = false;
        return tfm_internal_fwu_abort(image_id);
    } else {
        /* No image with the provided UUID is currently being installed. */
        return PSA_ERROR_INVALID_ARGUMENT;
    }
}

/*
 * Fixme: Temporarily implement abort as infinite loop,
 * will replace it later.
 */
static void tfm_abort(void)
{
    while (1)
        ;
}

static void fwu_signal_handle(psa_signal_t signal, fwu_func_t pfn)
{
    psa_status_t status;

    status = psa_get(signal, &msg);
    if (status != PSA_SUCCESS) {
        return;
    }

    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        status = pfn();
        psa_reply(msg.handle, status);
        break;
    case PSA_IPC_DISCONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        tfm_abort();
    }
}
#endif

psa_status_t tfm_fwu_init(void)
{
#ifdef TFM_PSA_API
    psa_signal_t signals = 0;

    if (fwu_bootloader_init() != 0) {
        tfm_abort();
    }

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & TFM_FWU_WRITE_SIGNAL) {
            fwu_signal_handle(TFM_FWU_WRITE_SIGNAL, tfm_fwu_write_ipc);
        } else if (signals & TFM_FWU_INSTALL_SIGNAL) {
            fwu_signal_handle(TFM_FWU_INSTALL_SIGNAL, tfm_fwu_install_ipc);
        } else if (signals & TFM_FWU_ABORT_SIGNAL) {
            fwu_signal_handle(TFM_FWU_ABORT_SIGNAL, tfm_fwu_abort_ipc);
        } else if (signals & TFM_FWU_QUERY_SIGNAL) {
            fwu_signal_handle(TFM_FWU_QUERY_SIGNAL, tfm_fwu_query_ipc);
        } else if (signals & TFM_FWU_REQUEST_REBOOT_SIGNAL) {
            fwu_signal_handle(TFM_FWU_REQUEST_REBOOT_SIGNAL,
                              tfm_fwu_request_reboot_ipc);
        } else if (signals & TFM_FWU_ACCEPT_SIGNAL) {
            fwu_signal_handle(TFM_FWU_ACCEPT_SIGNAL, tfm_fwu_accept_ipc);
        } else {
            tfm_abort();
        }
    }
#else
    return fwu_bootloader_init();
#endif
}
