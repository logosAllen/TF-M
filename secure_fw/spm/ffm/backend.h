/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BACKEND_H__
#define __BACKEND_H__

#include <stdint.h>
#include "psa/error.h"
#include "spm_ipc.h"

#define BACKEND_IPC                 0
#define BACKEND_DEFAULT             BACKEND_IPC
#define BACKEND_NUM                 (BACKEND_IPC + 1)

typedef psa_status_t (*messaging_fn_t)(struct service_t *p_serv,
                                       struct tfm_msg_body_t *p_msg);

struct backend_inst_t {
    messaging_fn_t          fn_messaging;       /* Messagen processing  */
};

#endif /* __BACKEND_H__ */
