/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_H__
#define __RSE_COMMS_H__

#include <stdint.h>
#include <stdbool.h>
#include "platform_error_codes.h"
#include "rse_comms_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Initializes the RSE communications layer.
 *
 * This function sets up the communication infrastructure used by the RSE communications
 * system, including any underlying hardware or transport mechanisms.
 *
 * \return TFM_PLAT_ERR_SUCCESS on successful initialization, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_init(void);

/**
 * \brief Sends a message using the RSE communications layer.
 *
 * This function transmits a message to a remote node as defined in the provided
 * message structure.
 *
 * \param[in] msg      Pointer to a message structure containing metadata and payload.
 * \param[in] msg_size Size of the message payload in bytes.
 *
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_send_msg(const struct rse_msg_t *msg, size_t msg_size);

/**
 * \brief Sends a reply message using the RSE communications layer.
 *
 * This function transmits a reply message to a remote node, typically in response
 * to a previously received message.
 *
 * \param[in] reply      Pointer to a reply structure containing metadata and payload.
 * \param[in] reply_size Size of the reply payload in bytes.
 *
 * \return TFM_PLAT_ERR_SUCCESS on success, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_send_reply(const struct rse_reply_t *reply, size_t reply_size);

/**
 * \brief Waits for a message from a specific remote node.
 *
 * This function blocks until a message is available from the specified remote node ID.
 *
 * \param[in] remote_id The ID of the remote node to wait for a message from.
 *
 * \return TFM_PLAT_ERR_SUCCESS when a message is available, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_wait_msg(uint8_t remote_id);

/**
 * \brief Receives a message from a specific remote node.
 *
 * This function retrieves a message sent by the specified remote node and stores it in
 * the provided message structure. This message can be a new message or a response
 * to a previously sent message.
 *
 * \param[in]  remote_id    The ID of the remote node to receive the message from.
 * \param[out] msg          Pointer to a message structure to populate with the received data.
 * \param[in]  buffer_size  Size of the buffer allocated for the message.
 * \param[out] msg_size     Pointer to a variable that will be set with the actual size of the received message.
 *
 * \return TFM_PLAT_ERR_SUCCESS on successful reception, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_receive_msg(uint8_t remote_id, struct rse_msg_t *msg,
                                          size_t buffer_size, size_t *msg_size);

/**
 * \brief Receives a reply message from a specific remote node.
 *
 * This function retrieves a reply sent by the specified remote node and stores it in
 * the provided reply structure. This is usually in response to a message previously
 * sent using \ref rse_comms_send_msg.
 *
 * \param[in]  remote_id    The ID of the remote node to receive the reply from.
 * \param[out] reply        Pointer to a reply structure to populate with the received data.
 * \param[in]  buffer_size  Size of the buffer allocated for the reply.
 * \param[out] reply_size   Pointer to a variable that will be set with the actual size of the received reply.
 *
 * \return TFM_PLAT_ERR_SUCCESS on successful reception, or an appropriate error code.
 */
enum tfm_plat_err_t rse_comms_receive_reply(uint8_t remote_id, struct rse_reply_t *reply,
                                            size_t buffer_size, size_t *reply_size);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_H__ */
