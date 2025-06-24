/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file    staged_boot.c
 * \brief   Images loading from host flash to staging area.
 */

#include <stdint.h>
#include <string.h>

#include "atu_rse_drv.h"
#include "atu_config.h"
#include "bootutil/bootutil_log.h"
#include "device_definition.h"
#include "flash_map/flash_map.h"
#include "flash_layout.h"
#include "platform_base_address.h"
#include "staging_config.h"

#ifdef RSE_GPT_SUPPORT
/* Final patched GPT Image contain both FIPs */
#define FIP_COUNT 1
#else
#define FIP_COUNT 2
#endif

/* ATU Slot Configuration */
#define STAGING_AREA_FIP_A_ATU_SLOT          0
#define STAGING_AREA_FIP_B_ATU_SLOT          STAGING_AREA_FIP_A_ATU_SLOT + 1
#define HOST_FLASH_FIP_A_ATU_SLOT            STAGING_AREA_FIP_B_ATU_SLOT + 1
#define HOST_FLASH_FIP_B_ATU_SLOT            HOST_FLASH_FIP_A_ATU_SLOT + 1

extern ARM_DRIVER_FLASH FLASH_DEV_NAME;

static uint64_t fip_reloc_addr[FIP_COUNT] = {
        STAGING_AREA_FIP_A_BASE_S, /* FIP_A staged logical address in DRAM */
#if FIP_COUNT > 1
        STAGING_AREA_FIP_B_BASE_S  /* FIP_B staged logical address in DRAM */
#endif /* FIP_COUNT > 1 */
};

static uint32_t fip_logical_addr[FIP_COUNT] = {
        HOST_FLASH_FIP_A_BASE_S,
#if FIP_COUNT > 1
        HOST_FLASH_FIP_B_BASE_S
#endif /* FIP_COUNT > 1 */
};

static struct flash_area fip_flash_map[FIP_COUNT] = {
    {
        .fa_id = 1, /* FIP A */
        .fa_device_id = FLASH_DEVICE_ID,
        .fa_driver = &FLASH_DEV_NAME,
        .fa_off = 0,   /* FIP A src addr */
        .fa_size = HOST_FIP_MAX_SIZE,
    },
#if FIP_COUNT > 1
    {
        .fa_id = 2, /* FIP B */
        .fa_device_id = FLASH_DEVICE_ID,
        .fa_driver = &FLASH_DEV_NAME,
        .fa_off = 0x800000,   /* FIP B src addr */
        .fa_size = HOST_FIP_MAX_SIZE,
    }
#endif /* FIP_COUNT > 1 */
};

const struct atu_region_map_t atu_regions_dynamic[] =
{
    {
        .region_idx = STAGING_AREA_FIP_A_ATU_SLOT,
        .phys_addr = STAGING_AREA_FIP_A_BASE_S_PHYSICAL,
        .log_addr = STAGING_AREA_FIP_A_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = 0,
    },
#if FIP_COUNT > 1
    {
        .region_idx = STAGING_AREA_FIP_B_ATU_SLOT,
        .phys_addr = STAGING_AREA_FIP_B_BASE_S_PHYSICAL,
        .log_addr = STAGING_AREA_FIP_B_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = 0,
    },
#endif
    {
        .region_idx = HOST_FLASH_FIP_A_ATU_SLOT,
        .phys_addr = HOST_FLASH_FIP_A_BASE_S_PHYSICAL,
        .log_addr = HOST_FLASH_FIP_A_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = 0,
    },
#if FIP_COUNT > 1
    {
        .region_idx = HOST_FLASH_FIP_A_ATU_SLOT,
        .phys_addr = HOST_FLASH_FIP_B_BASE_S_PHYSICAL,
        .log_addr = HOST_FLASH_FIP_B_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = 0,
    }
#endif
};

int32_t run_staged_boot(void)
{
    int i, rc;
    struct flash_area *fap_src;
    enum atu_error_t atu_err;

    atu_err = atu_drv_init(ATU_DEV_S, atu_regions_static, atu_stat_count);
    if (atu_err != 0) {
        BOOT_LOG_ERR("Failed to initialize ATU");
        return -1;
    }

    for (i = 0; i < ARRAY_SIZE(atu_regions_dynamic), i++) {
        atu_err = atu_map_addr(&ATU_DEV_S, &atu_regions_dynamic[i]);
        if (atu_err != 0) {
            BOOT_LOG_ERR("Failed to create ATU dynamic configs");
            return -1;
        }
    }

    for (i = 0; i < FIP_COUNT; i++) {
        fap_src = &fip_flash_map[i];
        if (fip_logical_addr[i] < HOST_ACCESS_BASE_S) {
            BOOT_LOG_ERR("Invalid fip_logical_addr[%d] = %x", i, fip_logical_addr[i]);
            return -1;
        }
        fap_src->fa_off = fip_logical_addr[i] - HOST_ACCESS_BASE_S;

        rc = flash_area_read(fap_src,
                             0,
                             (uint64_t *)fip_reloc_addr[i],
                             fap_src->fa_size);
        if (rc != 0) {
            return -1;
        }

        BOOT_LOG_INF("FIP: %d relocated to address 0x%x", i, fip_reloc_addr[i]);
    }

    for (i = 0; i < ARRAY_SIZE(atu_regions_dynamic), i++) {
        atu_err = atu_free_addr(&ATU_DEV_S, atu_regions_dynamic[i].log_addr);
        if (atu_err != 0) {
            BOOT_LOG_ERR("Failed to clear ATU dynamic configs");
            return -1;
        }
    }

    atu_err = atu_drv_deinit(ATU_DEV_S, atu_stat_count);
    if (atu_err != 0) {
        BOOT_LOG_ERR("Failed to deinitialize ATU");
        return -1;
    }

    return 0;
}
