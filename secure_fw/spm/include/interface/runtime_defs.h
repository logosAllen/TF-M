/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RUNTIME_DEFS_H__
#define __RUNTIME_DEFS_H__

typedef void (*entry_fn_t)(void);

struct runtime_metadata_t {
    entry_fn_t secd_entry;
};

#endif /* __RUNTIME_DEFS_H__ */
