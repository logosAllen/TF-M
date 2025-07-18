/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_PROTOCOL_POINTER_ACCESS_H__
#define __RSE_COMMS_PROTOCOL_POINTER_ACCESS_H__

#include "cmsis_compiler.h"
#include "rse_comms.h"
#include "rse_comms_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_plat_err_t rse_protocol_pointer_access_serialize_msg(
    struct rse_comms_msg_def_t *req, struct rse_psa_pointer_access_msg_t *msg, size_t *msg_size);

enum tfm_plat_err_t
rse_protocol_pointer_access_deserialize_msg(struct rse_comms_msg_def_t *req,
                                            struct rse_psa_pointer_access_msg_t *msg);

enum tfm_plat_err_t
rse_protocol_pointer_access_serialize_reply(struct rse_comms_msg_def_t *req,
                                            struct rse_psa_pointer_access_reply_t *reply,
                                            size_t *reply_size);

enum tfm_plat_err_t
rse_protocol_pointer_access_deserialize_reply(struct rse_comms_msg_def_t *req,
                                              struct rse_psa_pointer_access_reply_t *reply);

enum tfm_plat_err_t rse_protocol_pointer_access_error(struct rse_comms_msg_def_t *req);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_PROTOCOL_POINTER_ACCESS_H__ */
