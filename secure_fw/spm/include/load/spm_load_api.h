/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* ! This file is for SPM load usage, no including by other components ! */
#ifndef __SPM_LOAD_API_H__
#define __SPM_LOAD_API_H__

#include "asset_defs.h"
#include "partition_defs.h"
#include "service_defs.h"
#include "spm_ipc.h"

/* Length of extendable variables in partition load type */
#define LOAD_INFO_EXT_LENGTH                2
/*
 * Argument "p_loadinfo" must have be a "struct partition_load_info_t *" type
 * and must be validated before using.
 */
#define LOAD_INFSZ_BYTES(p_loadinfo)                                       \
    (sizeof(*(p_loadinfo)) + LOAD_INFO_EXT_LENGTH * sizeof(uintptr_t) +    \
     (p_loadinfo)->ndeps * sizeof(uint32_t) +                              \
     (p_loadinfo)->nservices * sizeof(struct service_load_info_t) +        \
     (p_loadinfo)->nassets * sizeof(struct asset_desc_t))

/* 'Allocate' stack based on load info */
#define LOAD_ALLOCED_STACK_ADDR(p_loadinfo) (*((uintptr_t *)(p_loadinfo + 1)))

#define LOAD_GET_DEPS(p_loadinfo)                                          \
    ((uintptr_t)(p_loadinfo + 1) + LOAD_INFO_EXT_LENGTH * sizeof(uintptr_t))

#define LOAD_GET_SERVICES(p_loadinfo)                                      \
    ((uintptr_t)LOAD_GET_DEPS(p_loadinfo) +                                \
     (p_loadinfo)->ndeps * sizeof(uint32_t))

#define LOAD_GET_ASSETS(p_loadinfo)                                        \
    ((uintptr_t)LOAD_GET_SERVICES(p_loadinfo) +                            \
     (p_loadinfo)->nservices * sizeof(struct service_load_info_t))

/*
 * Allocate a partition object and return if a load is successful.
 * An 'assured' function, return NULL for no more partitions and
 * return a valid pointer if succeed. Other errors simply panic
 * the system and never return.
 */
struct partition_t *load_a_partition_assured(void);

/*
 * Allocated numbers of service objects based on given partition.
 * Link services with 'list_head' if it is provided.
 * An 'assured' function, errors simply panic the system and never return.
 */
void load_services_assured(struct partition_t *p_partition,
                           struct service_t **list_head);

#endif /* __SPM_LOAD_API_H__ */
