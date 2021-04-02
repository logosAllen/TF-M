/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SERVICE_PARTITON_DEFS_H__
#define __SERVICE_PARTITON_DEFS_H__

#include <stddef.h>
#include <stdint.h>
#include "spm_partition_defs.h"
#include "psa/service.h"
#include "region.h"


#define PART_REGION_ADDR(partition, region) \
    (uint32_t)&REGION_NAME(Image$$, partition, region)

/* Privileged definitions for partition thread mode */
#define TFM_PARTITION_UNPRIVILEGED_MODE         0
#define TFM_PARTITION_PRIVILEGED_MODE           1

/*
 * Partition static data - flags
 * bit 0: APP_ROT
 * bit 1: PSA_ROT
 * bit 2: IPC
 * bit 16 - 8: priority
 */
#define SPM_PART_FLAG_APP_ROT                   0x01
#define SPM_PART_FLAG_PSA_ROT                   0x02
#define SPM_PART_FLAG_IPC                       0x04

#define THRD_PRIOR_OFFSET                       8
#define THRD_PRIOR_MASK                         0xFF
#define THRD_PRIOR_HIGHEST                      0x00
#define THRD_PRIOR_MEDIUM                       0x7F
#define THRD_PRIOR_LOWEST                       0xFF

#define TFM_PRIORITY_HIGH              (THRD_PRIOR_HIGHEST << THRD_PRIOR_OFFSET)
#define TFM_PRIORITY_NORMAL            (THRD_PRIOR_MEDIUM << THRD_PRIOR_OFFSET)
#define TFM_PRIORITY_LOW               (THRD_PRIOR_LOWEST << THRD_PRIOR_OFFSET)
#define TFM_PRIORITY(LEVEL)            TFM_PRIORITY_##LEVEL

#define GET_PRIOR_FROM_FLAG(flag)               \
    (((flag) >> THRD_PRIOR_OFFSET) & THRD_PRIOR_MASK)

/*
 * Service static data - flags
 * bit 0: NS
 * bit 1: stateless
 * bit 15 - 8: version policy
 */
#define SERVICE_NS_CLIENTS                      0x01
#define SERVICE_STATELESS                       0x02

#define TFM_VERSION_POLICY_RELAXED              0x0
#define TFM_VERSION_POLICY_STRICT               0x1
#define SERVICE_VERSION_POLICY_MASK             0xFF
#define SERVICE_VERSION_POLICY_OFF              8

#define SERVICE_GET_NS_INDICATOR(flag)          ((flag) & SERVICE_NS_CLIENTS)
#define SERVICE_GET_STATELESS_INDICATOR(flag)   ((flag) & SERVICE_STATELESS)
#define SERVICE_GET_VERSION_POLICY(flag)        \
    (((flag) >> SERVICE_VERSION_POLICY_OFF) & SERVICE_VERSION_POLICY_MASK)

/* Length of extendable variables in partition static type */
#define STATIC_INFO_EXT_LENGTH                  2
#define STATIC_INFSZ_BYTES(ps)                                      \
    (sizeof(*(ps)) + STATIC_INFO_EXT_LENGTH * sizeof(uintptr_t) +   \
     (ps->ndeps) * sizeof(uint32_t) +                               \
     (ps->nservices) * sizeof(struct service_static_info_t))

/* reserved */
#define STRID_TO_STRING_PTR(strid)              (char *)(strid)
#define STRING_PTR_TO_STRID(str)                (uintprt_t)(str)

#define ENTRY_TO_POSITION(x)                    (x)
#define POSITION_TO_ENTRY(x)                    (X)

#if TFM_LVL == 3
/**
 * Holds isolation memory regions used by a partition. Could be extended if
 * more isolation regions are required.
 */
struct partition_iso_mem_t {
    uintptr_t start;
    uintptr_t limit;
};
#endif

/* Common service and partition structure type */
struct service_static_info_t {
    uintptr_t       name_strid;         /* String ID for name                 */
    psa_signal_t    signal;             /* Service signal                     */
    uint32_t        sid;                /* Service ID                         */
    uint32_t        flags;              /* Flags: NS/stateless/version policy */
    uint32_t        version;            /* Service version                    */
}__attribute__((aligned(4)));

struct partition_static_info_t {
    uint32_t        psa_ff_ver;         /* Encode the version with magic      */
    uint32_t        pid;                /* Partition ID                       */
    uint32_t        flags;              /* ARoT/PRoT, SFN/IPC, priority       */
    sp_entry_point  entry_pos;          /* Entry point position               */
    size_t          stack_size;         /* Static size                        */
    size_t          heap_size;          /* Heap size                          */
    uint32_t        ndeps;              /* Dependency number                  */
    uint32_t        nservices;          /* Service number                     */
    uintptr_t       plat_cookie;        /* A cookie for platform binding      */
#if TFM_LVL == 3
    struct partition_iso_mem_t mems;    /* Partition isolation memories       */
#endif
    uintptr_t       vars[];             /* Struct extendable indicator        */
}__attribute__((aligned(4)));

#endif /* __SERVICE_PARTITON_DEFS_H__ */
