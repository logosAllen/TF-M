/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_PROTOCOL_STRUCTURED_H__
#define __RSE_COMMS_PROTOCOL_STRUCTURED_H__

#include "rse_comms.h"
#include "rse_comms_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_plat_err_t rse_protocol_structured_serialize_msg(struct rse_comms_msg_def_t *req,
                                                          struct rse_structured_msg_t *msg,
                                                          size_t *msg_size);

enum tfm_plat_err_t rse_protocol_structured_deserialize_msg(struct rse_comms_msg_def_t *req,
                                                            struct rse_structured_msg_t *msg);

enum tfm_plat_err_t rse_protocol_structured_serialize_reply(struct rse_comms_msg_def_t *req,
                                                            struct rse_structured_reply_t *reply,
                                                            size_t *reply_size);

enum tfm_plat_err_t rse_protocol_structured_deserialize_reply(struct rse_comms_msg_def_t *req,
                                                              struct rse_structured_reply_t *reply);

enum tfm_plat_err_t rse_protocol_structured_error(struct rse_comms_msg_def_t *req);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_PROTOCOL_STRUCTURED_H__ */
