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

#include "secure_fw/partitions/tfm_service_list.inc"
#include "tfm_spm_db_ipc.inc"

/* Partition static data region */
REGION_DECLARE(Image$$, TFM_SP_STATIC_LIST, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_SP_STATIC_LIST, $$RO$$Limit);

static uintptr_t ldinf_sa = PART_REGION_ADDR(TFM_SP_STATIC_LIST, $$RO$$Base);
static uintptr_t ldinf_ea = PART_REGION_ADDR(TFM_SP_STATIC_LIST, $$RO$$Limit);

/* Allocate runtime space for partition from the pool. Static allocation. */
static struct partition_t *tfm_allocate_partition_assuredly(void)
{
    static uint32_t partition_pool_pos = 0;
    struct partition_t *p_partition_allocated = NULL;

    if (partition_pool_pos >= g_spm_partition_db.partition_count) {
        return NULL;
    }

    p_partition_allocated = &g_spm_partition_db.partitions[partition_pool_pos];
    partition_pool_pos++;

    return p_partition_allocated;
}

/* Allocate runtime space for service from the pool. Static allocation. */
static struct service_t *tfm_allocate_service_assuredly(uint32_t service_count)
{
    static uint32_t service_pool_pos = 0;
    struct service_t *p_service_allocated = NULL;
    uint32_t num_of_services = sizeof(g_services) / sizeof(struct service_t);

    if ((service_count == 0) ||
        (service_count > num_of_services) ||
        (service_pool_pos >= num_of_services) ||
        (service_pool_pos + service_count > num_of_services)) {
            return NULL;
    }

    p_service_allocated = &g_services[service_pool_pos];
    service_pool_pos += service_count;

    return p_service_allocated;
}

struct partition_t *load_a_partition_assuredly(void)
{
    struct partition_load_info_t *p_cmninf;
    struct partition_t           *partition;

    if ((UINTPTR_MAX - ldinf_sa < sizeof(struct partition_load_info_t)) ||
        (ldinf_sa + sizeof(struct partition_load_info_t) >= ldinf_ea)) {
        return NULL;
    }

    p_cmninf = (struct partition_load_info_t *)ldinf_sa;

    if ((UINTPTR_MAX - ldinf_sa < LOAD_INFSZ_BYTES(p_cmninf)) ||
        (ldinf_sa + LOAD_INFSZ_BYTES(p_cmninf) > ldinf_ea))   {
        tfm_core_panic();
    }

    /* Magic ensures data integrity */
    if ((p_cmninf->psa_ff_ver & PARTITION_INFO_MAGIC_MASK)
        != PARTITION_INFO_MAGIC) {
        tfm_core_panic();
    }

    if ((p_cmninf->psa_ff_ver & PARTITION_INFO_VERSION_MASK)
        > PSA_FRAMEWORK_VERSION) {
        tfm_core_panic();
    }

    if (!(p_cmninf->flags & SPM_PART_FLAG_IPC)) {
        tfm_core_panic();
    }

    partition = tfm_allocate_partition_assuredly();
    partition->p_static = p_cmninf;

    ldinf_sa += LOAD_INFSZ_BYTES(p_cmninf);

    return partition;
}

void load_services_assuredly(struct partition_t *p_partition,
                             struct service_t **conn_services_head,
                             struct service_t **stateless_services,
                             uint32_t stateless_servnum)
{
    uint32_t i, servflags, hindex;
    struct service_t *services;
    const struct partition_load_info_t *p_cmninf;
    struct service_load_info_t *p_serv_ldinf;

    if (p_partition == NULL || stateless_servnum != STATIC_HANDLE_NUM_LIMIT) {
        tfm_core_panic();
    }

    p_cmninf = p_partition->p_static;
    services =  tfm_allocate_service_assuredly(p_cmninf->nservices);

    /* If there are no services, subsequent loop won't run. */
    p_serv_ldinf = (struct service_load_info_t *)LOAD_INFO_SERVICE(p_cmninf);

    for (i = 0; i < p_cmninf->nservices; i++) {
        p_partition->signals_allowed |= p_serv_ldinf[i].signal;
        services[i].p_ldinf = &p_serv_ldinf[i];
        services[i].partition = p_partition;

        BI_LIST_INIT_NODE(&services[i].handle_list);
        BI_LIST_INIT_NODE(&services[i].list);

        /* Populate the p_service of stateless_servrefs[] */
        servflags = p_serv_ldinf[i].flags;
        if (SERVICE_IS_STATELESS(servflags)) {
            hindex = SERVICE_GET_STATELESS_HINDEX(servflags);
            if (hindex < stateless_servnum &&
                stateless_services[hindex] == NULL) {
                stateless_services[hindex] = &services[i];
            } else {
                tfm_core_panic();
            }
            /* Skip chaining stateless services as they won't be looked-up. */
            continue;
        }

        if (conn_services_head) {
            if (*conn_services_head) {
                BI_LIST_INSERT_AFTER(&(*conn_services_head)->list,
                                     &services[i].list);
            } else {
                *conn_services_head = &services[i];
            }
        }
    }
}
