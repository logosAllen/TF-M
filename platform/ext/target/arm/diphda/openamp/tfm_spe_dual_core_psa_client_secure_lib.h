/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SPE_DUAL_CORE_PSA_CLIENT_SECURE_LIB_H__
#define __TFM_SPE_DUAL_CORE_PSA_CLIENT_SECURE_LIB_H__

#include "tfm_openamp_lib.h"

void init_dual_core_psa_client_secure_lib(void);
void deliver_msg_to_tfm_spe(void *private);
void send_service_reply_to_non_secure(int32_t reply, void *private);
int32_t register_msg_to_spe_and_verify(void **private,
                        const void *data, size_t len);

#endif /* __TFM_SPE_DUAL_CORE_PSA_CLIENT_SECURE_LIB_H__ */
