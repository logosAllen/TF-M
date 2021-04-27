/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __ASSET_DEFS_H__
#define __ASSET_DEFS_H__

#include <stdint.h>

/* Asset description type. */
#define ASSET_ATTR_ADDR_ALIGNMENT               (~0x7UL)
#define ASSET_ATTR_START_READ_BIT               (0x1)
#define ASSET_ATTR_START_WRITE_BIT              (0x2)
#define ASSET_ATTR_LIMIT_SYMBOL                 ((uintptr_t)-1)
#define ASSET_ATTR_START_ALIGNED_ADDR(x)    ((x) & ASSET_ATTR_ADDR_ALIGNMENT)

struct asset_desc_t {
    uintptr_t attr_start;                /* Attributed asset start          */
    uintptr_t attr_limit;                /* Attributed asset limit          */
};

#endif /* __ASSET_DEFS_H__ */
