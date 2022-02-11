/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RUNTIME_DEFS_H__
#define __RUNTIME_DEFS_H__

#include <stdint.h>

#include "psa/error.h"
#include "psa/service.h"

typedef void (*entry_fn_t)(void);

/* SFN defs */
typedef psa_status_t (*service_fn_t)(psa_msg_t *msg);
typedef psa_status_t (*sfn_init_fn_t)(void);

/*
 *          Metadata Format
 *+-------------------------------------+
 *|     Common runtime metadata         |
 *+-----SFN Partition only below--------+
 *|     SFN Partition entry_init        |
 *+-------------------------------------+
 *|     SFN-signal Maps                 |
 *+-------------------------------------+
 */

/* SFN Partition Specific */
struct sfn_signal_map_t {
    uintptr_t       sfn;
    psa_signal_t    signal;
};

/* Common metadata */
struct runtime_metadata_t {
    entry_fn_t sub_entry;
};

#endif /* __RUNTIME_DEFS_H__ */
