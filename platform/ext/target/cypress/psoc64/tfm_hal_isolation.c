/*
 * Copyright (c) 2020-2023, Arm Limited. All rights reserved.
 * Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon
 * company) or an affiliate of Cypress Semiconductor Corporation. All rights
 * reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "array.h"
#include "cy_device.h"
#include "mmio_defs.h"
#include "target_cfg.h"
#include "tfm_api.h"
#include "tfm_hal_defs.h"
#include "tfm_hal_isolation.h"
#include "tfm_multi_core.h"
#include "tfm_plat_defs.h"
#include "tfm_peripherals_def.h"
#include "utilities.h"
#include "load/asset_defs.h"
#include "load/spm_load_api.h"

/* Macros to encode boundary attributes. */
#define HANDLE_CUSTOMIZE_POS            0
#define HANDLE_CUSTOMIZE_MASK           (0x1UL << HANDLE_CUSTOMIZE_POS)
#define HANDLE_ATTR_NS_POS              30
#define HANDLE_ATTR_NS_MASK             (0x1UL << HANDLE_ATTR_NS_POS)
#define HANDLE_ATTR_PRIV_POS            31
#define HANDLE_ATTR_PRIV_MASK           (0x1UL << HANDLE_ATTR_PRIV_POS)
#define HANDLE_SET_ATTR_PRIV(boundary)                  \
    ((uintptr_t)((uint32_t)boundary | HANDLE_ATTR_PRIV_MASK | HANDLE_CUSTOMIZE_MASK))
#define HANDLE_SET_ATTR_NS(boundary)                    \
    ((uintptr_t)((uint32_t)boundary | HANDLE_ATTR_NS_MASK | HANDLE_CUSTOMIZE_MASK))
#define HANDLE_IS_PRIV(boundary)                        \
    ((!!((uint32_t)boundary & HANDLE_CUSTOMIZE_MASK)) & \
     (!!((uint32_t)boundary & HANDLE_ATTR_PRIV_MASK)))
#define HANDLE_IS_NS_AGENT(boundary)                    \
    ((!!((uint32_t)boundary & HANDLE_CUSTOMIZE_MASK)) & \
     (!!((uint32_t)boundary & HANDLE_ATTR_NS_MASK)))
#define HANDLE_GET_PLDINFO(boundary)                    \
    (struct partition_load_info_t *)(boundary &         \
     ~(HANDLE_CUSTOMIZE_MASK | HANDLE_ATTR_NS_MASK | HANDLE_ATTR_PRIV_MASK))

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(
                                            uintptr_t *p_spm_boundary)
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

    *p_spm_boundary = HANDLE_SET_ATTR_PRIV(*p_spm_boundary);

    return TFM_HAL_SUCCESS;
}

enum tfm_hal_status_t tfm_hal_memory_check(uintptr_t boundary,
                                           uintptr_t base,
                                           size_t size,
                                           uint32_t access_type)
{
    enum tfm_status_e status;
    uint32_t flags = 0;

    if ((access_type & TFM_HAL_ACCESS_READWRITE) == TFM_HAL_ACCESS_READWRITE) {
        flags |= MEM_CHECK_MPU_READWRITE;
    } else if (access_type & TFM_HAL_ACCESS_READABLE) {
        flags |= MEM_CHECK_MPU_READ;
    } else {
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    if (!HANDLE_IS_PRIV(boundary)) {
        flags |= MEM_CHECK_MPU_UNPRIV;
    }

    if (HANDLE_IS_NS_AGENT(boundary)) {
        flags |= MEM_CHECK_NONSECURE;
    }

    status = tfm_has_access_to_region((const void *)base, size, flags);
    if (status != TFM_SUCCESS) {
         return TFM_HAL_ERROR_MEM_FAULT;
    }

    return TFM_HAL_SUCCESS;
}

/*
 * Bind boundary value with the address of p_ldinf, making other HAL
 * implementation more convenient.
 * This reference defines a boundary encoding scheme based on p_ldinf address:
 *  -Bit[0]:  Flag to indicate whether customized flag is encoded in boundary value.
 *            0: Boundary value is p_ldinf address, no flag encoded.
 *            1: Customized flag (priv/unpriv, ns_agent) is encoded into boundary.
 *  -Bit[30]: Privilege flag
 *  -Bit[31]: NS agent flag
 *
 * Note: This implementation relies on memory address alignment. If the target has
 * a specific usage for LSB of p_ldinf address, please double check before applying
 * this reference implementation.
 */
enum tfm_hal_status_t tfm_hal_bind_boundary(
                                    const struct partition_load_info_t *p_ldinf,
                                    uintptr_t *p_boundary)
{
    bool privileged;
#if CONFIG_TFM_MMIO_REGION_ENABLE == 1
    uint32_t i, j;
    const struct asset_desc_t *p_asset;
#endif

    if (!p_ldinf || !p_boundary) {
        return TFM_HAL_ERROR_GENERIC;
    }

    *p_boundary = (uintptr_t)p_ldinf;

#if TFM_ISOLATION_LEVEL == 1
    privileged = true;
    *p_boundary = HANDLE_SET_ATTR_PRIV(*p_boundary);
#else
    privileged = IS_PSA_ROT(p_ldinf);

    if (privileged) {
        *p_boundary = HANDLE_SET_ATTR_PRIV(*p_boundary);
    }
#endif

    if (IS_NS_AGENT(p_ldinf)) {
        *p_boundary = HANDLE_SET_ATTR_NS(*p_boundary);
    }

#if CONFIG_TFM_MMIO_REGION_ENABLE == 1
    p_asset = LOAD_INFO_ASSET(p_ldinf);

    /*
     * Validate if the named MMIO of partition is allowed by the platform.
     * Otherwise, skip validation.
     *
     * NOTE: Need to add validation of numbered MMIO if platform requires.
     */
    for (i = 0; i < p_ldinf->nassets; i++) {
        if (!(p_asset[i].attr & ASSET_ATTR_NAMED_MMIO)) {
            continue;
        }
        for (j = 0; j < ARRAY_SIZE(partition_named_mmio_list); j++) {
            if (p_asset[i].dev.dev_ref == partition_named_mmio_list[j]) {
                break;
            }
        }

        if (j == ARRAY_SIZE(partition_named_mmio_list)) {
            return TFM_HAL_ERROR_GENERIC;
        }
    }
#endif /* CONFIG_TFM_MMIO_REGION_ENABLE == 1 */

    return TFM_HAL_SUCCESS;
}

#if TFM_ISOLATION_LEVEL > 1
bool tfm_hal_boundary_need_switch(uintptr_t boundary_from,
                                  uintptr_t boundary_to)
{
    if (boundary_from == boundary_to) {
        return false;
    }

     if (HANDLE_IS_PRIV(boundary_from) && HANDLE_IS_PRIV(boundary_to)) {
        return false;
    }

    return true;
}

enum tfm_hal_status_t tfm_hal_switch_boundary(uintptr_t boundary_from,
                                              uintptr_t boundary_to)
{
    CONTROL_Type ctrl;

    if (!tfm_hal_boundary_need_switch(boundary_from, boundary_to)) {
        return TFM_HAL_SUCCESS;
    }

    /* Privileged level is required to be set always */
    ctrl.w = __get_CONTROL();
    ctrl.b.nPRIV = HANDLE_IS_PRIV(boundary_to) ? 0 : 1;
    __set_CONTROL(ctrl.w);

    return TFM_HAL_SUCCESS;
}
#endif /* TFM_ISOLATION_LEVEL > 1 */
