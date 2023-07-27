/*
 * Copyright (c) 2020-2023, Arm Limited. All rights reserved.
 * Copyright 2020-2022 NXP. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <arm_cmse.h>
#include <stddef.h>
#include <stdint.h>
#include "array.h"
#include "cmsis.h"
#include "Driver_Common.h"
#include "mmio_defs.h"
#include "mpu_armv8m_drv.h"
#include "region.h"
#include "target_cfg.h"
#include "tfm_hal_defs.h"
#include "tfm_hal_isolation.h"
#include "region_defs.h"
#include "tfm_peripherals_def.h"
#include "utilities.h"
#include "load/partition_defs.h"
#include "load/asset_defs.h"
#include "load/spm_load_api.h"
#include "fih.h"

extern const struct memory_region_limits memory_regions;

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

/* Define Peripherals NS address range for the platform */
#define PERIPHERALS_BASE_NS_START (0x40000000)
#define PERIPHERALS_BASE_NS_END   (0x4FFFFFFF)

/* It can be retrieved from the MPU_TYPE register. */
#define MPU_REGION_NUM                  8

#ifdef CONFIG_TFM_ENABLE_MEMORY_PROTECT
static uint32_t n_configured_regions = 0;
struct mpu_armv8m_dev_t dev_mpu_s = { MPU_BASE };

#ifdef CONFIG_TFM_PARTITION_META
REGION_DECLARE(Image$$, TFM_SP_META_PTR, $$ZI$$Base);
REGION_DECLARE(Image$$, TFM_SP_META_PTR, $$ZI$$Limit);
#endif

#if TFM_ISOLATION_LEVEL == 3
REGION_DECLARE(Image$$, PT_RO_START, $$Base);
REGION_DECLARE(Image$$, PT_RO_END, $$Base);
REGION_DECLARE(Image$$, PT_PRIV_RWZI_START, $$Base);
REGION_DECLARE(Image$$, PT_PRIV_RWZI_END, $$Base);

static struct mpu_armv8m_region_cfg_t isolation_regions[] = {
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_RO_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_RO_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_CODE_IDX,
        MPU_ARMV8M_XN_EXEC_OK,
        MPU_ARMV8M_AP_RO_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
    /* For isolation Level 3, set up static isolation for privileged data.
     * Unprivileged data is dynamically set during Partition scheduling.
     */
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_PRIV_RWZI_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_PRIV_RWZI_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RW_PRIV_ONLY,
        MPU_ARMV8M_SH_NONE,
    },
#ifdef CONFIG_TFM_PARTITION_META
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Base),
        (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Limit),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RW_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    }
#endif
};
#else /* TFM_ISOLATION_LEVEL == 3 */

REGION_DECLARE(Image$$, ER_VENEER, $$Base);
REGION_DECLARE(Image$$, VENEER_ALIGN, $$Limit);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE_END, $$RO$$Limit);
REGION_DECLARE(Image$$, TFM_APP_CODE_START, $$Base);
REGION_DECLARE(Image$$, TFM_APP_CODE_END, $$Base);
REGION_DECLARE(Image$$, TFM_APP_RW_STACK_START, $$Base);
REGION_DECLARE(Image$$, TFM_APP_RW_STACK_END, $$Base);

#endif /* TFM_ISOLATION_LEVEL == 3 */
#endif /* CONFIG_TFM_ENABLE_MEMORY_PROTECT */

FIH_RET_TYPE(enum tfm_hal_status_t) tfm_hal_set_up_static_boundaries(
                                            uintptr_t *p_spm_boundary)
{
    fih_int fih_rc = FIH_FAILURE;
    /* Set up isolation boundaries between SPE and NSPE */
    sau_and_idau_cfg();

    if (mpc_init_cfg() != ARM_DRIVER_OK) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }

    if (ppc_init_cfg() != ARM_DRIVER_OK) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }

    /* Set up static isolation boundaries inside SPE */
#ifdef CONFIG_TFM_ENABLE_MEMORY_PROTECT
    struct mpu_armv8m_dev_t dev_mpu_s = { MPU_BASE };

    mpu_armv8m_clean(&dev_mpu_s);
#if TFM_ISOLATION_LEVEL == 3
    int32_t i;

    /*
     * Update MPU region numbers. The numbers start from 0 and are continuous.
     * Under isolation level3, at lease one MPU region is reserved for private
     * data asset.
     */
    if (ARRAY_SIZE(isolation_regions) >= MPU_REGION_NUM) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    for (i = 0; i < ARRAY_SIZE(isolation_regions); i++) {
        /* Update region number */
        isolation_regions[i].region_nr = i;
        /* Enable regions */
        FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &isolation_regions[i]);
        if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
            FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
        }
    }
    n_configured_regions = i;
#else /* TFM_ISOLATION_LEVEL == 3 */
    struct mpu_armv8m_region_cfg_t region_cfg;

    /* Veneer region */
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base = (uint32_t)&REGION_NAME(Image$$, ER_VENEER, $$Base);
    region_cfg.region_limit =
        (uint32_t)&REGION_NAME(Image$$, VENEER_ALIGN, $$Limit);
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_CODE_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RO_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_OK;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;

#if TARGET_DEBUG_LOG //NXP
    SPMLOG_DBGMSGVAL("Veneers starts from : ", region_cfg.region_base);
    SPMLOG_DBGMSGVAL("Veneers ends at : ", region_cfg.region_base +
                                           region_cfg.region_limit);
#endif

    /* TFM Core unprivileged code region */
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base =
        (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE_START, $$RO$$Base);
    region_cfg.region_limit =
        (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE_END, $$RO$$Limit);
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_CODE_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RO_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_OK;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;

#if TARGET_DEBUG_LOG //NXP
    SPMLOG_DBGMSGVAL("Code section starts from : ", region_cfg.region_base);
    SPMLOG_DBGMSGVAL("Code section ends at : ", region_cfg.region_base +
                                                region_cfg.region_limit);
#endif

    /* RO region */
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base =
        (uint32_t)&REGION_NAME(Image$$, TFM_APP_CODE_START, $$Base);
    region_cfg.region_limit =
        (uint32_t)&REGION_NAME(Image$$, TFM_APP_CODE_END, $$Base);
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_CODE_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RO_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_OK;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;

#if TARGET_DEBUG_LOG //NXP
    SPMLOG_DBGMSGVAL("RO APP CODE starts from : ", region_cfg.region_base);
    SPMLOG_DBGMSGVAL("RO APP CODE ends at : ", region_cfg.region_base +
                                               region_cfg.region_limit);
#endif

    /* RW, ZI and stack as one region */
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base =
        (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_START, $$Base);
    region_cfg.region_limit =
        (uint32_t)&REGION_NAME(Image$$, TFM_APP_RW_STACK_END, $$Base);
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DATA_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;

#if TARGET_DEBUG_LOG //NXP
    SPMLOG_DBGMSGVAL("RW, ZI APP starts from : ", region_cfg.region_base);
    SPMLOG_DBGMSGVAL("RW, ZI APP ends at : ", region_cfg.region_base +
                                              region_cfg.region_limit);
#endif

    /* NS Data, mark as nonpriviladged */ //NXP
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base = NS_DATA_START;
    region_cfg.region_limit = NS_DATA_LIMIT;
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DATA_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;

#if TARGET_DEBUG_LOG
    SPMLOG_DBGMSGVAL("NS Data starts from : ", region_cfg.region_base);
    SPMLOG_DBGMSGVAL("NS Data ends at : ", region_cfg.region_base +
                                           region_cfg.region_limit);
#endif

#ifdef CONFIG_TFM_PARTITION_META
    /* TFM partition metadata pointer region */
    region_cfg.region_nr = n_configured_regions;
    region_cfg.region_base =
     (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Base);
    region_cfg.region_limit =
     (uint32_t)&REGION_NAME(Image$$, TFM_SP_META_PTR, $$ZI$$Limit);
    region_cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DATA_IDX;
    region_cfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
    region_cfg.attr_sh = MPU_ARMV8M_SH_NONE;
    region_cfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
    FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &region_cfg);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
    n_configured_regions++;
#endif /* CONFIG_TFM_PARTITION_META */
#endif /* TFM_ISOLATION_LEVEL == 3 */

    /* Enable MPU */
    FIH_CALL(mpu_armv8m_enable, fih_rc, &dev_mpu_s,
             PRIVILEGED_DEFAULT_ENABLE, HARDFAULT_NMI_ENABLE);
    if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }
#endif

    *p_spm_boundary = HANDLE_SET_ATTR_PRIV(*p_spm_boundary);

    FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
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
FIH_RET_TYPE(enum tfm_hal_status_t) tfm_hal_bind_boundary(
                                    const struct partition_load_info_t *p_ldinf,
                                    uintptr_t *p_boundary)
{
    bool privileged;
#if CONFIG_TFM_MMIO_REGION_ENABLE == 1
    uint32_t i, j;
    const struct asset_desc_t *p_asset;
    struct platform_data_t *plat_data_ptr;
#if TFM_ISOLATION_LEVEL == 2
    struct mpu_armv8m_region_cfg_t localcfg;
    fih_int fih_rc = FIH_FAILURE;
#endif /* TFM_ISOLATION_LEVEL == 2 */
#endif /* CONFIG_TFM_MMIO_REGION_ENABLE == 1 */

    if (!p_ldinf || !p_boundary) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }

    /* Address of p_ldinf should be 4 bytes aligned. */
    SPM_ASSERT(((uint32_t)p_ldinf & 0x1UL) == 0);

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
            /* The MMIO asset is not in the allowed list of platform. */
            FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
        }
        /* Assume PPC & MPC settings are required even under level 1 */
        plat_data_ptr = REFERENCE_TO_PTR(p_asset[i].dev.dev_ref,
                                         struct platform_data_t *);
        ppc_configure_to_secure(plat_data_ptr, privileged);
#if TFM_ISOLATION_LEVEL == 2
        /*
         * Static boundaries are set. Set up MPU region for MMIO.
         * Setup regions for unprivileged assets only.
         */
        if (!privileged) {
            localcfg.region_base = plat_data_ptr->periph_start;
            localcfg.region_limit = plat_data_ptr->periph_limit;
            localcfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DEVICE_IDX;
            localcfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
            localcfg.attr_sh = MPU_ARMV8M_SH_NONE;
            localcfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
            localcfg.region_nr = n_configured_regions++;

            FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &localcfg);
            if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
                FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
            }
        }
#endif /* TFM_ISOLATION_LEVEL == 2 */
    }
#endif /* CONFIG_TFM_MMIO_REGION_ENABLE == 1 */

    FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
}

FIH_RET_TYPE(enum tfm_hal_status_t) tfm_hal_memory_check(
                                           uintptr_t boundary, uintptr_t base,
                                           size_t size, uint32_t access_type)
{
    int flags = 0;

    /* If size is zero, this indicates an empty buffer and base is ignored */
    if (size == 0) {
        FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
    }

    if (!base) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_INVALID_INPUT));
    }

    if ((access_type & TFM_HAL_ACCESS_READWRITE) == TFM_HAL_ACCESS_READWRITE) {
        flags |= CMSE_MPU_READWRITE;
    } else if (access_type & TFM_HAL_ACCESS_READABLE) {
        flags |= CMSE_MPU_READ;
    } else {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_INVALID_INPUT));
    }

    if (!HANDLE_IS_PRIV(boundary)) {
        flags |= CMSE_MPU_UNPRIV;
    }

    if (HANDLE_IS_NS_AGENT(boundary)) {
        CONTROL_Type ctrl;
        ctrl.w = __TZ_get_CONTROL_NS();
        if (ctrl.b.nPRIV == 1) {
            flags |= CMSE_MPU_UNPRIV;
        } else {
            flags &= ~CMSE_MPU_UNPRIV;
        }
        flags |= CMSE_NONSECURE;
    }

    if (cmse_check_address_range((void *)base, size, flags) != NULL) {
        FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
    } else {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_MEM_FAULT));
    }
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

FIH_RET_TYPE(enum tfm_hal_status_t) tfm_hal_switch_boundary(uintptr_t boundary_from,
                                                            uintptr_t boundary_to)
{
    CONTROL_Type ctrl;
    bool privileged = HANDLE_IS_PRIV(boundary_to);
#if TFM_ISOLATION_LEVEL == 3
#if CONFIG_TFM_MMIO_REGION_ENABLE == 1
    struct platform_data_t *plat_data_ptr;
#endif
    struct partition_load_info_t *p_ldinf = HANDLE_GET_PLDINFO(boundary_to);
    struct mpu_armv8m_region_cfg_t localcfg;
    uint32_t i;
    const struct asset_desc_t *rt_mem;
    fih_int fih_rc = FIH_FAILURE;
#endif

    if (!tfm_hal_boundary_need_switch(boundary_from, boundary_to)) {
        FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
    }

    /* Privileged level is required to be set always */
    ctrl.w = __get_CONTROL();
    ctrl.b.nPRIV = privileged ? 0 : 1;
    __set_CONTROL(ctrl.w);

#if TFM_ISOLATION_LEVEL == 3
    /* Update regions, for unprivileged partitions only */
    if (privileged) {
        FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
    }

    if (!p_ldinf) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }

    /* Setup runtime memory first */
    localcfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
    localcfg.attr_sh = MPU_ARMV8M_SH_NONE;

    rt_mem = LOAD_INFO_ASSET(p_ldinf);
    /*
     * The first item is the only runtime memory asset.
     * Platforms with many memory assets please check this part.
     */
    for (i = 0; i < p_ldinf->nassets; i++) {
        localcfg.region_nr = n_configured_regions + i;
        if (!(rt_mem[i].attr & ASSET_ATTR_MMIO)) {
            localcfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DATA_IDX;
            localcfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
            localcfg.region_base = rt_mem[i].mem.start;
            localcfg.region_limit = rt_mem[i].mem.limit;
            FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &localcfg);
            if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
                FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
            }
        }
#if CONFIG_TFM_MMIO_REGION_ENABLE == 1
        else {
            plat_data_ptr = REFERENCE_TO_PTR(rt_mem[i].dev.dev_ref,
                                             struct platform_data_t *);
            localcfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DEVICE_IDX;
            localcfg.attr_access = (rt_mem[i].attr & ASSET_ATTR_READ_WRITE)?
                                    MPU_ARMV8M_AP_RW_PRIV_UNPRIV :
                                    MPU_ARMV8M_AP_RO_PRIV_UNPRIV;
            localcfg.region_base = plat_data_ptr->periph_start;
            localcfg.region_limit = plat_data_ptr->periph_limit;
            FIH_CALL(mpu_armv8m_region_enable, fih_rc, &dev_mpu_s, &localcfg);
            if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
                FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
            }
        }
#endif /* CONFIG_TFM_MMIO_REGION_ENABLE == 1 */
    }
    /* Disable unused regions */
    for (i = n_configured_regions + i; i < MPU_REGION_NUM; i++) {
        FIH_CALL(mpu_armv8m_region_disable, fih_rc, &dev_mpu_s, i);
        if (fih_not_eq(fih_rc, fih_int_encode(MPU_ARMV8M_OK))) {
            FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
        }
    }
#endif /* TFM_ISOLATION_LEVEL == 3 */
    FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
}
#endif /* TFM_ISOLATION_LEVEL > 1 */

/*------------------- SAU/IDAU configuration functions -----------------------*/

void sau_and_idau_cfg(void)
{
    /* Ensure all memory accesses are completed */
    __DMB();

    /* Enables SAU */
    TZ_SAU_Enable();

    /* Configures SAU regions to be non-secure */
    SAU->RNR  = 0U;
    SAU->RBAR = (memory_regions.non_secure_partition_base
                & SAU_RBAR_BADDR_Msk);
    SAU->RLAR = (memory_regions.non_secure_partition_limit
                & SAU_RLAR_LADDR_Msk)
                | SAU_RLAR_ENABLE_Msk;

    SAU->RNR  = 1U;
    SAU->RBAR = (NS_DATA_START & SAU_RBAR_BADDR_Msk);
    SAU->RLAR = (NS_DATA_LIMIT & SAU_RLAR_LADDR_Msk) | SAU_RLAR_ENABLE_Msk;

    /* Configures veneers region to be non-secure callable */
    SAU->RNR  = 2U;
    SAU->RBAR = (memory_regions.veneer_base  & SAU_RBAR_BADDR_Msk);
    SAU->RLAR = (memory_regions.veneer_limit & SAU_RLAR_LADDR_Msk)
                | SAU_RLAR_ENABLE_Msk
                | SAU_RLAR_NSC_Msk;

    /* Configure the peripherals space */
    SAU->RNR  = 3U;
    SAU->RBAR = (PERIPHERALS_BASE_NS_START & SAU_RBAR_BADDR_Msk);
    SAU->RLAR = (PERIPHERALS_BASE_NS_END & SAU_RLAR_LADDR_Msk)
                | SAU_RLAR_ENABLE_Msk;

#ifdef BL2
    /* Secondary image partition */
    SAU->RNR  = 4U;
    SAU->RBAR = (memory_regions.secondary_partition_base  & SAU_RBAR_BADDR_Msk);
    SAU->RLAR = (memory_regions.secondary_partition_limit & SAU_RLAR_LADDR_Msk)
                | SAU_RLAR_ENABLE_Msk;
#endif /* BL2 */

    /* Ensure the write is completed and flush pipeline */
    __DSB();
    __ISB();
}

void ppc_configure_to_secure(struct platform_data_t *platform_data, bool privileged)
{
#ifdef AHB_SECURE_CTRL
    /* Clear NS flag for peripheral to prevent NS access */
    if(platform_data && platform_data->periph_ppc_bank)
    {
        /*  0b00..Non-secure and Non-priviledge user access allowed.
         *  0b01..Non-secure and Privilege access allowed.
         *  0b10..Secure and Non-priviledge user access allowed.
         *  0b11..Secure and Priviledge/Non-priviledge user access allowed.
         */
        /* Set to secure and privileged user access 0x3. */
        *platform_data->periph_ppc_bank = (*platform_data->periph_ppc_bank) | (((privileged == true)?0x3:0x2) << (platform_data->periph_ppc_loc));
    }
#endif
#ifdef TRDC
    /* If the peripheral is not shared with non-secure world, give it SEC access */
    if (platform_data && platform_data->nseEnable == false)
    {
        trdc_mbc_memory_block_config_t mbcBlockConfig;

        (void)memset(&mbcBlockConfig, 0, sizeof(mbcBlockConfig));
    
        mbcBlockConfig.nseEnable  = false;
    
        mbcBlockConfig.domainIdx = 0;       /* Core domain */
        mbcBlockConfig.mbcIdx = platform_data->mbcIdx;
        mbcBlockConfig.slaveMemoryIdx = platform_data->slaveMemoryIdx;
        mbcBlockConfig.memoryBlockIdx = platform_data->memoryBlockIdx;
 
        if (privileged == true)
            mbcBlockConfig.memoryAccessControlSelect = TRDC_ACCESS_CONTROL_POLICY_SEC_PRIV_INDEX;
        else
            mbcBlockConfig.memoryAccessControlSelect = TRDC_ACCESS_CONTROL_POLICY_SEC_INDEX;
        
        TRDC_MbcSetMemoryBlockConfig(TRDC, &mbcBlockConfig);
    }
#endif    
}

#ifdef TFM_FIH_PROFILE_ON
/* This function is responsible for checking all critical isolation configurations. */
fih_int tfm_hal_verify_static_boundaries(void)
{
    int32_t result = TFM_HAL_ERROR_GENERIC;
    
        /* Check if SAU is enabled */
    if(((SAU->CTRL & SAU_CTRL_ENABLE_Msk) == SAU_CTRL_ENABLE_Msk)
#ifdef AHB_SECURE_CTRL
        /* Check if AHB secure controller check is enabled */
        && (AHB_SECURE_CTRL->MISC_CTRL_DP_REG == AHB_SECURE_CTRL->MISC_CTRL_REG) &&
    #ifdef SECTRL_MISC_CTRL_REG_ENABLE_SECURE_CHECKING /* Different definition name for LPC55S36 */
        ((AHB_SECURE_CTRL->MISC_CTRL_REG & SECTRL_MISC_CTRL_REG_ENABLE_SECURE_CHECKING(0x1U)) == SECTRL_MISC_CTRL_REG_ENABLE_SECURE_CHECKING(0x1U)) 
    #else
        ((AHB_SECURE_CTRL->MISC_CTRL_REG & AHB_SECURE_CTRL_MISC_CTRL_REG_ENABLE_SECURE_CHECKING(0x1U)) == AHB_SECURE_CTRL_MISC_CTRL_REG_ENABLE_SECURE_CHECKING(0x1U)) 
    #endif 
#endif /* AHB_SECURE_CTRL */
    )
    {
       result = TFM_HAL_SUCCESS;
    }

    FIH_RET(fih_int_encode(result));
}
#endif /* TFM_FIH_PROFILE_ON */
