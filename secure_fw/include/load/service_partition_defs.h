/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SERVICE_PARTITION_DEFS_H__
#define __SERVICE_PARTITION_DEFS_H__

#include <stddef.h>
#include <stdint.h>
#include "partition_static_load.h"
#include "spm_partition_defs.h"
#include "psa/service.h"
#include "region.h"

/* Encode a magic number into version for validating partition info */
#define PARTITION_INFO_VERSION_MASK             (0x0000FFFF)
#define PARTITION_INFO_MAGIC_MASK               (0xFFFF0000)
#define PARTITION_INFO_MAGIC                    (0x5F5F0000)

/* Privileged definitions for partition thread mode */
#define TFM_PARTITION_UNPRIVILEGED_MODE         (0U)
#define TFM_PARTITION_PRIVILEGED_MODE           (1U)

/*
 * Partition static data - flags
 * bit 7-0: priority
 * bit 8: APP_ROT
 * bit 9: PSA_ROT
 * bit 10: IPC
 */
#define SPM_PART_FLAG_APP_ROT                   (1U << 8)
#define SPM_PART_FLAG_PSA_ROT                   (1U << 9)
#define SPM_PART_FLAG_IPC                       (1U << 10)

#define TFM_PRIORITY(LEVEL)                     PTXN_PRI_##LEVEL

#define PARTITION_GET_PRIOR(flag)               ((flag) & PTXN_PRI_MASK)

/*
 * Service static data - flags
 * bit 7-0: version policy
 * bit 8: NS accessible
 * bit 9: stateless
 */
#define SERVICE_FLAG_NS_ACCESSIBLE              (1U << 8)
#define SERVICE_FLAG_STATELESS                  (1U << 9)

#define TFM_VERSION_POLICY_RELAXED              (0x0)
#define TFM_VERSION_POLICY_STRICT               (0x1)
#define SERVICE_VERSION_POLICY_MASK             (0xFF)

#define SERVICE_GET_NS_INDICATOR(flag)          \
    ((flag) & SERVICE_FLAG_NS_ACCESSIBLE)
#define SERVICE_GET_STATELESS_INDICATOR(flag)   \
    ((flag) & SERVICE_FLAG_STATELESS)
#define SERVICE_GET_VERSION_POLICY(flag)        \
    ((flag) & SERVICE_VERSION_POLICY_MASK)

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

/* Common service and partition structure type */
struct service_static_info_t {
    uintptr_t       name_strid;         /* String ID for name               */
    psa_signal_t    signal;             /* Service signal                   */
    uint32_t        sid;                /* Service ID                       */
    uint32_t        flags;              /* Flags                            */
    uint32_t        version;            /* Service version                  */
} __attribute__((aligned(4)));

struct partition_static_info_t {
    uint32_t        psa_ff_ver;         /* Encode the version with magic    */
    uint32_t        pid;                /* Partition ID                     */
    uint32_t        flags;              /* ARoT/PRoT, SFN/IPC, priority     */
    sp_entry_point  entry_pos;          /* Entry point position             */
    size_t          stack_size;         /* Static size                      */
    size_t          heap_size;          /* Heap size                        */
    uint32_t        ndeps;              /* Dependency number                */
    uint32_t        nservices;          /* Service number                   */
    uint32_t        nassets;            /* Asset numbers                    */
    uintptr_t       vars[];             /* Struct extendable indicator      */
} __attribute__((aligned(4)));

#endif /* __SERVICE_PARTITION_DEFS_H__ */
