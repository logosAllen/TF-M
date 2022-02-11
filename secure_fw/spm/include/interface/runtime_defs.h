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
 *          Metadata layout
 *+-------------------------------------+
 *|     Common runtime_metadata_t       |
 *+-----SFN Partition only below--------+
 *|     SFN Partition entry_init        |
 *+-------------------------------------+
 *|     SFN function addresses          |
 *+-------------------------------------+
 */

struct runtime_metadata_t {
    entry_fn_t secd_entry;
};

#endif /* __RUNTIME_DEFS_H__ */
