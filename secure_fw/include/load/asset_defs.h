/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __ASSET_DEFS_H__
#define __ASSET_DEFS_H__

#include <stdint.h>

/* Asset private data attribute */
#define ASSET_ATTR_READ                         (1U)
#define ASSET_ATTR_WRITE                        (1U << 1)
/* Bit is 1: peripheral, bit is 0: private data */
#define ASSET_ATTR_PPB                          (1U << 2)

struct asset_desc_t {
    uintptr_t addr_start;                       /* Asset start address  */
    uintptr_t addr_limit;                       /* Asset limit address  */
    uint32_t attr;                              /* Asset attribute      */
};

#endif /* __ASSET_DEFS_H__ */
