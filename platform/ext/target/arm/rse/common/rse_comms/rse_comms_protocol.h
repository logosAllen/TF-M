/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_PROTOCOL_H__
#define __RSE_COMMS_PROTOCOL_H__

#include "cmsis_compiler.h"
#include "rse_comms.h"
#include "rse_comms_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Serializes a rse_comms_msg_def_t into a rse_msg_t.
 *
 * \param[in]  req       The rse_comms_msg_def_t to serialize data from.
 * \param[out] msg       The msg to fill
 * \param[out] msg_size  The size of the msg that was filled.
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rse_protocol_serialize_msg(struct rse_comms_msg_def_t *req,
                                               struct rse_msg_t *msg, size_t *msg_size);

/**
 * \brief Convert a serialized message to a rse_comms_msg_def_t.
 *
 * \param[out] req               The rse_comms_msg_def_t to fill.
 * \param[in]  msg               The serialized message to extract data from.
 * \param[in]  msg_len           The size of the message.
 *
 * \note   The sanitization of the client request structure is the
 *         responsibility of the caller.
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rse_protocol_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                 struct rse_msg_t *msg, size_t msg_len);

/**
 * \brief Convert a a rse_comms_msg_def_t to a serialized reply.
 *
 * \param[in]  req               The rse_comms_msg_def_t to serialize data from.
 * \param[out] reply             The reply to fill.
 * \param[out] reply_size        The size of the reply that was filled.
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rse_protocol_serialize_reply(struct rse_comms_msg_def_t *req,
                                                 struct rse_reply_t *reply, size_t *reply_size);

/**
 * \brief Deserializes a serialized reply into a rse_comms_msg_def_t.
 *
 * \param[out] req        The rse_comms_msg_def_t to fill.
 * \param[in]  reply      The serialized reply to extract data from.
 * \param[in]  reply_len  The size of the reply
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rse_protocol_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                   struct rse_reply_t *reply, size_t reply_len);

/**
 * \brief Create a serialised error reply from a header and an error code.
 *        Intended to for the RSE to notify other nodes of errors during the message
 *        deserialization phase.
 *
 * \param[in]  req               The rse_comms_msg_def_t to serialize data from. If
 *                               the error occurred in allocation this pointer
 *                               may be NULL. This may not contain message
 *                               header information if the message
 *                               deserialize failed.
 * \param[in]  header            The header of the received
 *                               rse_comms_msg_t whose deserialization
 *                               caused the error.
 * \param[in]  error             The error code to be transmitted to the other node.
 * \param[out] reply             The reply to fill.
 * \param[out] reply_size        The size of the reply that was filled.
 *
 * \retval TFM_PLAT_ERR_SUCCESS  Operation succeeded.
 * \retval Other return code     Operation failed with an error code.
 */
enum tfm_plat_err_t rse_protocol_serialize_error(struct rse_comms_msg_def_t *req,
                                                 struct rse_comms_header_t *header, uint32_t error,
                                                 struct rse_reply_t *reply, size_t *reply_size);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_PROTOCOL_H__ */
