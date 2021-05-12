/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __ASSET_DEFS_H__
#define __ASSET_DEFS_H__

#include <stdint.h>

#define ASSET_ATTR_RD_BIT           (1U << 0)  /* '1' for readable address  */
#define ASSET_ATTR_WR_BIT           (1U << 1)  /* '1' for writable address  */
#define ASSET_ATTR_PPB_BIT          (1U << 2)  /* '1' for peripheral        */

#define PTR_TO_REFERENCE(x)         (uintptr_t)(x)
#define REFERENCE_TO_PTR(x, t)      (t)(x)

struct asset_desc_t {
    uintptr_t refx;                            /* Reference X               */
    uintptr_t refy;                            /* Reference Y               */
    uint32_t  attr;                            /* Attributes                */
};

#endif /* __ASSET_DEFS_H__ */
