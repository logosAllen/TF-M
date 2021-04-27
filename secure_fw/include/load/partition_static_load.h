/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PARTITION_STATIC_LOAD_H__
#define __PARTITION_STATIC_LOAD_H__

#include "service_partition_defs.h"

#define PTXN_PRI_HIGH                       (0x0)
#define PTXN_PRI_NORMAL                     (0x7F)
#define PTXN_PRI_LOW                        (0xFF)
#define PTXN_PRI_MASK                       (0xFF)

#define TO_THREAD_PRIORITY(x)               (x)

#define STRID_TO_STRING_PTR(strid)          (char *)(strid)
#define STRING_PTR_TO_STRID(str)            (uintptr_t)(str)

#define ENTRY_TO_POSITION(x)                (x)
#define POSITION_TO_ENTRY(x)                (X)

#define PTR_TO_POSITION(x)                  (x)
#define POSITION_TO_PTR(x)                  (x)

/* Length of extendable variables in partition static type */
#define STATIC_INFO_EXT_LENGTH              2
#define STATIC_INFSZ_BYTES(ps)                                      \
    (sizeof(*(ps)) + STATIC_INFO_EXT_LENGTH * sizeof(uintptr_t) +   \
     (ps->ndeps) * sizeof(uint32_t) +                               \
     (ps->nservices) * sizeof(struct service_static_info_t) +       \
     (ps->nassets) * sizeof(struct asset_desc_t))

#define STATIC_INF_DEPS(ps)                                         \
    ((uintptr_t)ps->vars + STATIC_INFO_EXT_LENGTH * sizeof(uintptr_t))
#define STATIC_INF_SERVICE(ps)                                      \
    ((uintptr_t)STATIC_INF_DEPS(ps) + ps->ndeps * sizeof(uint32_t))
#define STATIC_INF_ASSET(ps)                                        \
    ((uintptr_t)STATIC_INF_SERVICE(ps) +                            \
     ps->nservices * sizeof(struct service_static_info_t))

#endif /* __PARTITION_STATIC_LOAD_H__ */
