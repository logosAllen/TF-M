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
#include "load/spm_load_api.h"

/* BASIC TYPE DEFINATIONS */

/*
 * Runtime model-specific component initialization routine. This is
 * an `assuredly` function, would panic if any error occurred.
 */
typedef void (*comp_init_fn_t)(struct partition_t *p_pt,
                               uint32_t services_set);

/*
 * Runtime model-specific kick-off method for the whole system.
 * Returns a hardware-specific control value, which is transparent
 * to SPM common logic.
 */
typedef uint32_t (*system_run_fn_t)(void);

/* Runtime model-specific message handling mechanism. */
typedef psa_status_t (*messaging_fn_t)(struct service_t *p_serv,
                                       struct tfm_msg_body_t *p_msg);

struct backend_instance_t {
    comp_init_fn_t       comp_init_assuredly;
    system_run_fn_t      system_run;
    messaging_fn_t       messaging;
};

/* RUNTIME MODEL BACKENDS DELCARATION */
#define BACKEND_IPC                 0
#define BACKEND_DEFAULT             BACKEND_IPC
#define BACKEND_NUM                 (BACKEND_IPC + 1)

/* IPC backend */
extern const struct backend_instance_t backend_ipc;

/* The backend list */
extern const struct backend_instance_t *backends[BACKEND_NUM];

/* The component list, and a MACRO indicate this is not a common global. */
extern struct partition_head_t partitions_listhead;
#define PARTITION_LIST partitions_listhead

#endif /* __BACKEND_H__ */
