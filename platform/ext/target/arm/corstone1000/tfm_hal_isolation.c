/*
 * Copyright (c) 2020-2022, Arm Limited. All rights reserved.
 * Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon
 * company) or an affiliate of Cypress Semiconductor Corporation. All rights
 * reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_api.h"
#include "tfm_hal_defs.h"
#include "tfm_multi_core.h"
#include "tfm_hal_isolation.h"
#include "mpu_config.h"
#include "utilities.h"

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

#ifdef CONFIG_TFM_ENABLE_MEMORY_PROTECT

REGION_DECLARE(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE_END, $$RO$$Limit);
REGION_DECLARE(Image$$, TFM_APP_CODE_START, $$Base);
REGION_DECLARE(Image$$, TFM_APP_CODE_END, $$Base);
REGION_DECLARE(Image$$, TFM_APP_RW_STACK_START, $$Base);
REGION_DECLARE(Image$$, TFM_APP_RW_STACK_END, $$Base);
#ifdef CONFIG_TFM_PARTITION_META
REGION_DECLARE(Image$$, TFM_SP_META_PTR, $$ZI$$Base);
REGION_DECLARE(Image$$, TFM_SP_META_PTR, $$ZI$$Limit);
#endif /* CONFIG_TFM_PARTITION_META */

static void configure_mpu(uint32_t rnr, uint32_t base, uint32_t limit,
                          uint32_t is_xn_exec, uint32_t ap_permissions)
{
    uint32_t size; /* region size */
    uint32_t rasr; /* region attribute and size register */
    uint32_t rbar; /* region base address register */

    size = get_rbar_size_field(limit - base);

    rasr = ARM_MPU_RASR(is_xn_exec, ap_permissions, TEX, NOT_SHAREABLE,
            NOT_CACHEABLE, NOT_BUFFERABLE, SUB_REGION_DISABLE, size);
    rbar = base & MPU_RBAR_ADDR_Msk;

    ARM_MPU_SetRegionEx(rnr, rbar, rasr);
}

#endif /* CONFIG_TFM_ENABLE_MEMORY_PROTECT */

enum tfm_hal_status_t tfm_hal_set_up_static_boundaries(
                                            uintptr_t *p_spm_boundary)
{
#ifdef CONFIG_TFM_ENABLE_MEMORY_PROTECT
    uint32_t rnr = TFM_ISOLATION_REGION_START_NUMBER; /* current region number */
    uint32_t base; /* start address */
    uint32_t limit; /* end address */

    ARM_MPU_Disable();

    /* TFM Core unprivileged code region */
    base = (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base);
    limit = (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE_END, $$RO$$Limit);

    configure_mpu(rnr++, base, limit, XN_EXEC_OK, AP_RO_PRIV_UNPRIV);

    /* RO region */
    base = (uint32_t)&REGION_NAME(Image$$, TFM_APP_CODE_START, $$Base);
    limit = (uint32_t)&REGION_NAME(Image$$, TFM_APP_CODE_END, $$Base);

    configure_mpu(rnr++, base, limit, XN_EXEC_OK, AP_RO_PRIV_UNPRIV);

    /* RW, ZI and stack as one region */
    base = (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_START, $$Base);
    limit = (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base);

    configure_mpu(rnr++, base, limit, XN_EXEC_NOT_OK, AP_RW_PRIV_UNPRIV);

#ifdef CONFIG_TFM_PARTITION_META
    /* TFM partition metadata pointer region */
    base = (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Base);
    limit = (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Limit);

    configure_mpu(rnr++, base, limit, XN_EXEC_NOT_OK, AP_RW_PRIV_UNPRIV);
#endif

    arm_mpu_enable();

#endif /* CONFIG_TFM_ENABLE_MEMORY_PROTECT */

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

    /* NOTE: Need to add validation of numbered MMIO if platform requires. */
    /* Platform does not have a need for MMIO yet. */

    return TFM_HAL_SUCCESS;
}

#if TFM_ISOLATION_LEVEL > 1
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
#endif /* TFM_ISOLATION_LEVEL > 1 */
