/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <limits.h>
#include <stdint.h>
#include "lists.h"
#include "region.h"
#include "region_defs.h"
#include "spm_ipc.h"
#include "utilities.h"
#include "load/partition_defs.h"
#include "load/spm_load_api.h"
#include "load/service_defs.h"
#include "psa/client.h"

#include "tfm_spm_db_ipc.inc"

/* Partition static data region */
REGION_DECLARE(Image$$, TFM_SP_STATIC_LIST, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_SP_STATIC_LIST, $$RO$$Limit);

/* Partition and service runtime pool region */
REGION_DECLARE(Image$$, ER_PART_RT_POOL, $$ZI$$Base);
REGION_DECLARE(Image$$, ER_PART_RT_POOL, $$ZI$$Limit);
REGION_DECLARE(Image$$, ER_SERV_RT_POOL, $$ZI$$Base);
REGION_DECLARE(Image$$, ER_SERV_RT_POOL, $$ZI$$Limit);

static uintptr_t ldinf_sa = PART_REGION_ADDR(TFM_SP_STATIC_LIST, $$RO$$Base);
static uintptr_t ldinf_ea = PART_REGION_ADDR(TFM_SP_STATIC_LIST, $$RO$$Limit);
static uintptr_t part_pool_sa = PART_REGION_ADDR(ER_PART_RT_POOL, $$ZI$$Base);
static uintptr_t part_pool_ea = PART_REGION_ADDR(ER_PART_RT_POOL, $$ZI$$Limit);
static uintptr_t serv_pool_sa = PART_REGION_ADDR(ER_SERV_RT_POOL, $$ZI$$Base);
static uintptr_t serv_pool_ea = PART_REGION_ADDR(ER_SERV_RT_POOL, $$ZI$$Limit);

/* Allocate runtime space for partition from the pool. Static allocation. */
static struct partition_t *tfm_allocate_partition_assuredly(void)
{
    struct partition_t *p_part_allocated = (struct partition_t *)part_pool_sa;

    part_pool_sa += sizeof(struct partition_t);
    /* Pool space runs out */
    if (part_pool_sa > part_pool_ea) {
        tfm_core_panic();
    }

    return p_part_allocated;
}

/* Allocate runtime space for service from the pool. Static allocation. */
static struct service_t *tfm_allocate_service_assuredly(uint32_t service_count)
{
    struct service_t *p_serv_allocated = (struct service_t *)serv_pool_sa;

    if (service_count == 0) {
        return NULL;
    }

    serv_pool_sa += service_count * sizeof(struct service_t);
    /* Pool space runs out */
    if (serv_pool_sa > serv_pool_ea) {
        tfm_core_panic();
    }

    return p_serv_allocated;
}

struct partition_t *load_a_partition_assuredly(struct partition_t **head)
{
    struct partition_load_info_t *p_ptldinf;
    struct partition_t           *partition;

    if ((UINTPTR_MAX - ldinf_sa < sizeof(struct partition_load_info_t)) ||
        (ldinf_sa + sizeof(struct partition_load_info_t) >= ldinf_ea)) {
        return NULL;
    }

    p_ptldinf = (struct partition_load_info_t *)ldinf_sa;

    if ((UINTPTR_MAX - ldinf_sa < LOAD_INFSZ_BYTES(p_ptldinf)) ||
        (ldinf_sa + LOAD_INFSZ_BYTES(p_ptldinf) > ldinf_ea))   {
        tfm_core_panic();
    }

    /* Magic ensures data integrity */
    if ((p_ptldinf->psa_ff_ver & PARTITION_INFO_MAGIC_MASK)
        != PARTITION_INFO_MAGIC) {
        tfm_core_panic();
    }

    if ((p_ptldinf->psa_ff_ver & PARTITION_INFO_VERSION_MASK)
        > PSA_FRAMEWORK_VERSION) {
        tfm_core_panic();
    }

    if (!(p_ptldinf->flags & SPM_PART_FLAG_IPC)) {
        tfm_core_panic();
    }

    partition = tfm_allocate_partition_assuredly();
    partition->p_ldinf = p_ptldinf;

    ldinf_sa += LOAD_INFSZ_BYTES(p_ptldinf);

    if (head) {
        UNI_LIST_INSERT_AFTER(*head, partition);
    } else {
        tfm_core_panic();
    }

    return partition;
}

void load_services_assuredly(struct partition_t *p_partition,
                             struct service_t **connection_services_listhead,
                             struct service_t **stateless_service_reftbl,
                             size_t stateless_service_reftbl_size)
{
    uint32_t i, serv_ldflags, hidx;
    struct service_t *services;
    const struct partition_load_info_t *p_ptldinf;
    const struct service_load_info_t *p_servldinf;

    if ((p_partition == NULL) ||
        (stateless_service_reftbl_size !=
         STATIC_HANDLE_NUM_LIMIT * sizeof(*stateless_service_reftbl))) {
        tfm_core_panic();
    }

    p_ptldinf = p_partition->p_ldinf;
    p_servldinf = (struct service_load_info_t *)LOAD_INFO_SERVICE(p_ptldinf);

    /*
     * 'services' CAN be NULL when no services, which is a rational result.
     * The loop won't go in the NULL case.
     */
    services = tfm_allocate_service_assuredly(p_ptldinf->nservices);
    for (i = 0; i < p_ptldinf->nservices && services; i++) {
        p_partition->signals_allowed |= p_servldinf[i].signal;
        services[i].p_ldinf = &p_servldinf[i];
        services[i].partition = p_partition;
        services[i].next = NULL;

        BI_LIST_INIT_NODE(&services[i].handle_list);

        /* Populate the stateless service reference table */
        serv_ldflags = p_servldinf[i].flags;
        if (SERVICE_IS_STATELESS(serv_ldflags)) {

            if (!stateless_service_reftbl ||
                stateless_service_reftbl_size == 0) {
                tfm_core_panic();
            }

            hidx = SERVICE_GET_STATELESS_HINDEX(serv_ldflags);
            if (hidx < stateless_service_reftbl_size &&
                stateless_service_reftbl[hidx] == NULL) {
                stateless_service_reftbl[hidx] = &services[i];
            } else {
                tfm_core_panic();
            }
            /* Skip chaining stateless services as they won't be looked-up. */
            continue;
        }

        if (connection_services_listhead) {
            UNI_LIST_INSERT_AFTER(*connection_services_listhead, &services[i]);
        } else {
            tfm_core_panic();
        }
    }
}
