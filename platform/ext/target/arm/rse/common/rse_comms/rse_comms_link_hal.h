/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_LINK_HAL_H__
#define __RSE_COMMS_LINK_HAL_H__

#include <stdbool.h>
#include <stdint.h>
#include "platform_error_codes.h"
#include "rse_comms_link_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Retrieves the route (link ID) to the specified node.
 *
 * This function determines the appropriate communication link (route)
 * to send a message to the node.
 *
 * \param node_id The identifier of the target node.
 * \return The link ID corresponding to the link to send the message on.
 */
link_id_t rse_comms_hal_get_route(node_id_t node_id);

/**
 * \brief Retrieves the current node's identifier.
 *
 * This function obtains the node ID for the current device.
 *
 * \param[out] node_id Pointer to a variable where the node ID will be stored.
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_hal_get_my_node_id(node_id_t *node_id);

/**
 * \brief Sends a message over the specified communication link.
 *
 * This function sends a message to a remote node using the provided link ID.
 *
 * \param link_id      The link identifier to use for transmission.
 * \param message      Pointer to the message data to send.
 * \param message_size The size of the message in bytes.
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_hal_send_message(link_id_t link_id, const uint8_t *message,
                                               size_t message_size);

/**
 * \brief Waits for a message on the specified communication link.
 *
 * This function blocks until a message is received on the specified link.
 *
 * \note This is a blocking call. Consider updating to a non-blocking variant if needed.
 *
 * \param link_id The link identifier to wait on.
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_hal_wait_message(link_id_t link_id);

/**
 * \brief Receives a message from the specified communication link.
 *
 * This function receives a message from the given link and stores it in the provided buffer.
 *
 * \param link_id      The link identifier to receive the message from.
 * \param message      Pointer to the buffer where the received message will be stored.
 * \param buffer_size  The maximum size of the buffer.
 * \param[out] message_size Pointer to store the actual size of the received message.
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_hal_receive_message(link_id_t link_id, uint8_t *message,
                                                  size_t buffer_size, size_t *message_size);

/**
 * \brief Initializes the communication HAL layer.
 *
 * This function initializes internal data structures and hardware resources required
 * for communication.
 *
 * \return TFM_PLAT_ERR_SUCCESS on successful initialization, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_hal_init(void);

/* TODO: This is a bit of a hack as ideally all MHU device logic should
 * live within the link layer and not propogate up. Knowledge of which device
 * we are sending on is required by the SPM amongst other things so provide a
 * helper function here */
const void *rse_comms_hal_get_send_device(node_id_t node_id);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_LINK_HAL_H__ */
