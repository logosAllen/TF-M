/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file    atu_config.h
 * \brief   ATU configuration for BB24
 */

#ifndef _ATU_CONFIG_H_
#define _ATU_CONFIG_H_

#include "atu_rse_drv.h"
#include "platform_base_address.h"

extern const struct atu_region_map_t atu_regions_static[];
extern const uint8_t atu_stat_count;

#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof((arr)[0]))

/*
 * Referred from platform base address
 * Approximately 80 MB of logical address space is used for mapping the Host flash image.
 * 1 MB of logical address space is used for mapping the RSE COMMS requirement.
 */

/* ATU Hardware usage for the platform */
#define ATU_STATIC_SLOT_START               11
#define ATU_STATIC_SLOT_COUNT               4
#define ATU_STATIC_NON_SEC_LOG_ADDR_START   (HOST_ACCESS_BASE_NS    + (0xC000000))
#define ATU_STATIC_NON_SEC_LOG_ADDR_SIZE    (0x7000000)
#define ATU_STATIC_SEC_LOG_ADDR_START       (HOST_ACCESS_BASE_S     + (0xC000000))
#define ATU_STATIC_SEC_LOG_ADDR_SIZE        (0x7000000)

#define ATU_DYN_SLOT_START                  7
#define ATU_DYN_SLOT_COUNT                  17
#define ATU_DYN_NON_SEC_LOG_ADDR_START      (HOST_ACCESS_BASE_NS)
#define ATU_DYN_NON_SEC_LOG_ADDR_SIZE       (0x7000000)
#define ATU_DYN_SEC_LOG_ADDR_START          (HOST_ACCESS_BASE_S)
#define ATU_DYN_SEC_LOG_ADDR_SIZE           (0x7000000)

#if ATU_STATIC_SLOT_COUNT > (UINT32_MAX - ATU_STATIC_SLOT_START)
#error "Exceeded maximum number of static slots"
#endif

#if ATU_DYN_SLOT_START > (UINT32_MAX - ATU_DYN_SLOT_COUNT)
#error "Exceeded maximum number of dynamic slots"
#endif

// TODO: ATU_DYN_SLOT_COUNT max 32!!!!


#endif /* _ATU_CONFIG_H_ */
