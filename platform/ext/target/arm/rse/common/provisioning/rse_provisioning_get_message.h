/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_PROVISIONING_GET_MESSAGE_H__
#define __RSE_PROVISIONING_GET_MESSAGE_H__

#include <stddef.h>

#include "rse_provisioning_message.h"
#include "platform_error_codes.h"
#include "rse_provisioning_message_status.h"

enum tfm_plat_err_t
rse_provisioning_get_message(const struct rse_provisioning_message_t *message_buf,
                             size_t message_buf_size,
                             enum provisioning_staging_status expected_status);

#endif /* __RSE_PROVISIONING_GET_MESSAGE_H__ */
