/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_PROVISIONING_MESSAGE_HANDLER_H__
#define __RSE_PROVISIONING_MESSAGE_HANDLER_H__

#include "rse_provisioning_message.h"
#include "tfm_plat_defs.h"

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_plat_err_t handle_provisioning_message(const struct rse_provisioning_message_t *msg,
                                                size_t msg_size);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_PROVISIONING_MESSAGE_HANDLER_H__ */
