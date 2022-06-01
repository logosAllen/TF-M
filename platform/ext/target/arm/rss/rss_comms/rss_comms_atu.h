/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSS_COMMS_ATU_H__
#define __RSS_COMMS_ATU_H__

#include "tfm_plat_defs.h"
#include "rss_comms_atu_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t ref_counts[RSS_COMMS_ATU_REGION_AM];
} comms_atu_region_set_t;

enum tfm_plat_err_t comms_atu_add_region_to_set(comms_atu_region_set_t *set,
                                                uint8_t region);

enum tfm_plat_err_t comms_atu_get_rss_ptr_from_host_addr(uint8_t region,
                                                         uint64_t host_addr,
                                                         uint8_t **rss_ptr);
enum tfm_plat_err_t comms_atu_alloc_region(uint64_t host_addr, uint32_t size,
                                           uint8_t *region);
enum tfm_plat_err_t comms_atu_free_region(uint8_t region);

enum tfm_plat_err_t comms_atu_free_regions(comms_atu_region_set_t regions);

#ifdef __cplusplus
}
#endif

#endif /* __RSS_COMMS_ATU_H__ */
