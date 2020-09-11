/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*
 * This is a reference implementation of TF-M isolations based on the armv8m
 * MPU HW and the common linker scripts.
 */

#include <arm_cmse.h>
#include <cmsis.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "Driver_Common.h"
#include "mpu_armv8m_drv.h"
#include "region.h"
#include "target_cfg.h"
#include "tfm_hal_defs.h"
#include "tfm_hal_mpu_common.h"
#include "tfm_hal_isolation.h"
#include "tfm_plat_defs.h"

extern struct mpu_armv8m_dev_t dev_mpu_s;

static uint32_t g_static_region_cnt;

enum tfm_hal_status_t tfm_hal_memory_has_access(uintptr_t base,
                                                size_t size,
                                                uint32_t attr)
{
    int flags = 0;
    bool range_access_allowed_by_mpu = false;

    if (attr & TFM_HAL_ACCESS_NS) {
        CONTROL_Type ctrl;

        /* FIXME: need consider if ns has scheduled and changed priv mode. */
        ctrl.w = __TZ_get_CONTROL_NS();
        if (ctrl.b.nPRIV == 1) {
            attr |= TFM_HAL_ACCESS_UNPRIVILEGED;
        } else {
            attr &= ~TFM_HAL_ACCESS_UNPRIVILEGED;
        }
        flags |= CMSE_NONSECURE;
    }

    if (attr & TFM_HAL_ACCESS_UNPRIVILEGED) {
        flags |= CMSE_MPU_UNPRIV;
    }

    if ((attr & TFM_HAL_ACCESS_READABLE) && (attr & TFM_HAL_ACCESS_WRITABLE)) {
        flags |= CMSE_MPU_READWRITE;
    } else if (attr & TFM_HAL_ACCESS_READABLE) {
        flags |= CMSE_MPU_READ;
    } else {
        return TFM_HAL_ERROR_INVALID_INPUT;
    }

    range_access_allowed_by_mpu =
                    cmse_check_address_range((void *)base, size, flags) != NULL;

    if (!range_access_allowed_by_mpu) {
        return TFM_HAL_ERROR_MEM_FAULT;
    } else {
        return TFM_HAL_SUCCESS;
    }
}

enum tfm_hal_status_t tfm_hal_mpu_update_partition_boundary(uintptr_t start,
                                                            uintptr_t end)
{
    struct mpu_armv8m_region_cfg_t cfg;
    enum mpu_armv8m_error_t mpu_err;

    /* Partition boundary regions is right after static regions */
    cfg.region_nr = g_static_region_cnt;
    cfg.region_base = start;
    cfg.region_limit = end;
    cfg.region_attridx = MPU_ARMV8M_MAIR_ATTR_DATA_IDX;
    cfg.attr_access = MPU_ARMV8M_AP_RW_PRIV_UNPRIV;
    cfg.attr_exec = MPU_ARMV8M_XN_EXEC_NEVER;
    cfg.attr_sh = MPU_ARMV8M_SH_NONE;

    mpu_err = mpu_armv8m_region_enable(&dev_mpu_s, &cfg);
    if (mpu_err != MPU_ARMV8M_OK) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}

/******************************************************************************/
/*
 * The following are not HAL API implementations. But they are common for MPU
 * implementations. So put them in this file as well.
 */
#ifndef TFM_MULTI_CORE_TOPOLOGY
REGION_DECLARE(Load$$LR$$, LR_VENEER, $$Base);
REGION_DECLARE(Load$$LR$$, LR_VENEER, $$Limit);
#endif

REGION_DECLARE(Image$$, PT_CODE_START, $$Base);
REGION_DECLARE(Image$$, PT_CODE_END, $$Base);
REGION_DECLARE(Image$$, PT_RODATA_START, $$Base);
REGION_DECLARE(Image$$, PT_RODATA_END, $$Base);
#if TFM_LVL == 1
REGION_DECLARE(Image$$, PT_RWZI_START, $$Base);
REGION_DECLARE(Image$$, PT_RWZI_END, $$Base);
#elif TFM_LVL == 2
REGION_DECLARE(Image$$, PT_UNPRIV_RWZI_START, $$Base);
REGION_DECLARE(Image$$, PT_UNPRIV_RWZI_END, $$Base);
REGION_DECLARE(Image$$, PT_PRIV_RWZI_START, $$Base);
REGION_DECLARE(Image$$, PT_PRIV_RWZI_END, $$Base);
#elif TFM_LVL == 3
REGION_DECLARE(Image$$, PT_PRIV_RWZI_START, $$Base);
REGION_DECLARE(Image$$, PT_PRIV_RWZI_END, $$Base);
#endif

static struct mpu_armv8m_region_cfg_t isolation_regions[] = {
#ifndef TFM_MULTI_CORE_TOPOLOGY
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_VENEER, $$Base),
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_VENEER, $$Limit),
        MPU_ARMV8M_MAIR_ATTR_CODE_IDX,
        MPU_ARMV8M_XN_EXEC_OK,
        MPU_ARMV8M_AP_RO_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
#endif
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_CODE_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_CODE_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_CODE_IDX,
        MPU_ARMV8M_XN_EXEC_OK,
        MPU_ARMV8M_AP_RO_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_RODATA_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_RODATA_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RO_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
#if TFM_LVL == 1
    /* For Isolation Level 1, set all RW data accessable to unprivileged mode */
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_RWZI_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_RWZI_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RW_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
#elif TFM_LVL == 2
    /* For Isolation Level 2, isolate privileged and unprivileged data */
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_PRIV_RWZI_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_PRIV_RWZI_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RW_PRIV_ONLY,
        MPU_ARMV8M_SH_NONE,
    },
    {
        0, /* will be updated before using */
        (uint32_t)&REGION_NAME(Image$$, PT_UNPRIV_RWZI_START, $$Base),
        (uint32_t)&REGION_NAME(Image$$, PT_UNPRIV_RWZI_END, $$Base),
        MPU_ARMV8M_MAIR_ATTR_DATA_IDX,
        MPU_ARMV8M_XN_EXEC_NEVER,
        MPU_ARMV8M_AP_RW_PRIV_UNPRIV,
        MPU_ARMV8M_SH_NONE,
    },
#elif TFM_LVL == 3
    /* For isolation Level 3, set up static isolation for privileged data.
    * Unprivileged data is dynamically set during Partition sheduling.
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
#endif
};

enum tfm_plat_err_t tfm_mpu_setup_spe_static_boundaries(void)
{
    enum tfm_hal_status_t hal_status;
    enum mpu_armv8m_error_t mpu_err;
    uint32_t cnt, i;

    /* Clear all MPU regions */
    mpu_err = mpu_armv8m_clean(&dev_mpu_s);
    if (mpu_err != MPU_ARMV8M_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    /* Update MPU region numbers. The numbers start from 0 and are continuous */
    cnt = sizeof(isolation_regions)/sizeof(isolation_regions[0]);
    g_static_region_cnt = cnt;
    for (i = 0; i < cnt; i++) {
        /* Update region number */
        isolation_regions[i].region_nr = i;

        /* Enable regions */
        mpu_err = mpu_armv8m_region_enable(&dev_mpu_s, &isolation_regions[i]);
        if (mpu_err != MPU_ARMV8M_OK) {
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }
    }

    /* Enable MPU */
    mpu_err = mpu_armv8m_enable(&dev_mpu_s, PRIVILEGED_DEFAULT_ENABLE,
                                HARDFAULT_NMI_ENABLE);
    if (mpu_err != MPU_ARMV8M_OK) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    return TFM_PLAT_ERR_SUCCESS;
}
