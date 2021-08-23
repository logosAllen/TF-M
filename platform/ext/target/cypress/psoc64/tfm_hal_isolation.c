/*
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "array.h"
#include "cy_device.h"
#include "target_cfg.h"
#include "tfm_api.h"
#include "tfm_hal_defs.h"
#include "tfm_multi_core.h"
#include "tfm_plat_defs.h"
#include "tfm_peripherals_def.h"
#include "load/asset_defs.h"
#include "load/spm_load_api.h"

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(void)
{
    Cy_PDL_Init(CY_DEVICE_CFG);

    if (smpu_init_cfg() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    if (ppu_init_cfg() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    if (bus_masters_cfg() != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}

enum tfm_hal_status_t tfm_hal_memory_has_access(uintptr_t base,
                                                size_t size,
                                                uint32_t attr)
{
    enum tfm_status_e status;

    status = tfm_has_access_to_region((const void *)base, size, attr);
    if (status != TFM_SUCCESS) {
         return TFM_HAL_ERROR_MEM_FAULT;
    }

    return TFM_HAL_SUCCESS;
}

/*
 * Allowed named mmio and numbered partition mmio of this platform.
 * If platform has numbered MMIO, define them in the list. For example,
 * struct plat_numbered_mmio_t partition_numbered_mmio_list[] = {
 *     {base, size, attr},
 *     ...
 * };
 */
const uintptr_t partition_named_mmio_list[] = {
    (uintptr_t)TFM_PERIPHERAL_FPGA_IO,
    (uintptr_t)TFM_PERIPHERAL_UART1,
    (uintptr_t)TFM_PERIPHERAL_TIMER0,
    (uintptr_t)TFM_PERIPHERAL_STD_UART,
};

/*
 * Under all isolation levels, encode attributes into the returned
 * value for a simpler usage. SPM tells this returned value back to
 * platform when future operates. And SPM compares this value between
 * partitions to decide if a switching is necessary.
 */

#define HANDLE_PER_ATTR_BITS        0x4
#define HANDLE_ATTR_RW_POS          (1 << (HANDLE_PER_ATTR_BITS - 1))
#define HANDLE_ATTR_INDEX_MASK      (HANDLE_ATTR_RW_POS - 1)
#define HANDLE_ATTR_PRIV_MASK       HANDLE_ATTR_INDEX_MASK

enum tfm_hal_status_t tfm_hal_bind_partition(
                                    const struct partition_load_info_t *p_ldinf,
                                    void **pp_boundaries)
{
    uint32_t i, j;
    bool privileged;
    const struct asset_desc_t *p_asset;

#if TFM_LVL == 1
    privileged = true;
#else
    privileged = !!(p_ldinf->flags & SPM_PART_FLAG_PSA_ROT);
#endif

    p_asset = (const struct asset_desc_t *)LOAD_INFO_ASSET(p_ldinf);

    /*
     * Validate if partition mmio is allowsed by platform. Below cases are
     * allowed:
     * 1. A named mmio is matched.
     * 2. A numbered mmio is matched. (Not supported yet)
     * 3. It is a memory asset.
     */
    for (i = 0; i < p_ldinf->nassets; i++) {
        if (p_asset[i].attr & ASSET_ATTR_NAMED_MMIO) {
            for (j = 0; j < ARRAY_SIZE(partition_named_mmio_list); j++) {
                if (p_asset[i].dev.dev_ref == partition_named_mmio_list[j]) {
                    break;
                }
            }
        } else {
            continue;
        }
    }

    if (j == ARRAY_SIZE(partition_named_mmio_list)) {
        return TFM_HAL_ERROR_GENERIC;
    }

    *pp_boundaries = (void *)(((uint32_t)privileged) & HANDLE_ATTR_PRIV_MASK);

    return TFM_HAL_SUCCESS;
}

enum tfm_hal_status_t tfm_hal_update_boundaries(
                             const struct partition_load_info_t *p_ldinf,
                             void *p_boundaries)
{
    CONTROL_Type ctrl;
    bool privileged = !!((uint32_t)p_boundaries & HANDLE_ATTR_PRIV_MASK);

    /* Privileged level is required to be set always */
    ctrl.w = __get_CONTROL();
    ctrl.b.nPRIV = privileged ? 0 : 1;
    __set_CONTROL(ctrl.w);

    return TFM_HAL_SUCCESS;
}
