/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <assert.h>

#include "platform_error_codes.h"
#include "rse_comms_link_hal.h"
#include "rse_get_routing_tables.h"
#include "rse_get_rse_id.h"
#include "rse_comms_get_mhu.h"
#include "mhu.h"

static enum tfm_plat_err_t get_routing_tables_for_rse_id(const uint8_t **routing_tables,
                                                         size_t *routing_tables_size,
                                                         uint32_t *rse_id)
{
    enum tfm_plat_err_t plat_err;

    plat_err = rse_get_rse_id(rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    return rse_get_routing_tables(routing_tables, routing_tables_size, *rse_id);
}

link_id_t rse_comms_hal_get_route(node_id_t node_id)
{
    enum tfm_plat_err_t plat_err;
    uint32_t rse_id;
    const uint8_t *routing_tables;
    size_t routing_tables_size;

    plat_err = get_routing_tables_for_rse_id(&routing_tables, &routing_tables_size, &rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return 0;
    }

    assert(node_id != rse_id);

    if (node_id >= routing_tables_size) {
        return 0;
    }

    return routing_tables[node_id];
}

enum tfm_plat_err_t rse_comms_hal_get_my_node_id(node_id_t *node_id)
{
    uint32_t rse_id;
    enum tfm_plat_err_t plat_err;

    plat_err = rse_get_rse_id(&rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    *node_id = rse_id;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_comms_hal_send_message(link_id_t link_id, const uint8_t *message,
                                               size_t message_size)
{
    enum mhu_error_t mhu_err;
    const void *mhu_device;

    mhu_device = rse_comms_get_mhu_send(link_id);

    mhu_err = mhu_send_data((void *)mhu_device, message, message_size);
    if (mhu_err != MHU_ERR_NONE) {
        return (enum tfm_plat_err_t)mhu_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_comms_hal_wait_message(link_id_t link_id)
{
    enum mhu_error_t mhu_err;
    const void *mhu_device;

    mhu_device = rse_comms_get_mhu_receive(link_id);

    mhu_err = mhu_wait_data((void *)mhu_device);
    if (mhu_err != MHU_ERR_NONE) {
        return (enum tfm_plat_err_t)mhu_err;
    }

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_comms_hal_receive_message(link_id_t link_id, uint8_t *message,
                                                  size_t buffer_size, size_t *message_size)
{
    enum mhu_error_t mhu_err;
    const void *mhu_device;
    size_t size = buffer_size;

    mhu_device = rse_comms_get_mhu_receive(link_id);

    /* This MHU driver API is confusing, as the size argument is both an input parameter with the
     * size of the buffer and an output parameter specifying the size of data received */
    mhu_err = mhu_receive_data((void *)mhu_device, message, &size);
    if (mhu_err != MHU_ERR_NONE) {
        return (enum tfm_plat_err_t)mhu_err;
    }

    *message_size = size;

    return TFM_PLAT_ERR_SUCCESS;
}

enum tfm_plat_err_t rse_comms_hal_init(void)
{
    enum tfm_plat_err_t plat_err;
    enum mhu_error_t mhu_err;
    const void *mhu_sender, *mhu_receiver;
    uint32_t rse_id;
    const uint8_t *routing_tables;
    size_t routing_tables_size;

    plat_err = get_routing_tables_for_rse_id(&routing_tables, &routing_tables_size, &rse_id);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return plat_err;
    }

    for (node_id_t node = 0; node < routing_tables_size; node++) {
        if (node == rse_id) {
            continue;
        }

        mhu_sender = rse_comms_get_mhu_send(routing_tables[node]);
        mhu_err = mhu_init_sender((void *)mhu_sender);
        if (mhu_err != MHU_ERR_NONE) {
            return (enum tfm_plat_err_t)mhu_err;
        }

        mhu_receiver = rse_comms_get_mhu_receive(routing_tables[node]);
        mhu_err = mhu_init_receiver((void *)mhu_receiver);
        if (mhu_err != MHU_ERR_NONE) {
            return (enum tfm_plat_err_t)mhu_err;
        }
    }

    return TFM_PLAT_ERR_SUCCESS;
}

const void *rse_comms_hal_get_send_device(node_id_t node_id)
{
    link_id_t link_id;

    link_id = rse_comms_hal_get_route(node_id);
    assert(link_id != 0);

    return rse_comms_get_mhu_send(link_id);
}
