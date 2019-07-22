/*
 * Copyright (c) 2017-2019, Arm Limited. All rights reserved.
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "mpu_armv6m_drv.h"

/*
 * FixMe:
 * This is a beta quality driver for MPU in v6M. To be finalized.
 */

#define MINIMUM_MPU_REGION_SIZE 256

enum mpu_armv6m_error_t mpu_armv6m_enable(struct mpu_armv6m_dev_t *dev,
                                          uint32_t privdef_en,
                                          uint32_t hfnmi_en)
{
    /* No error checking */

    MPU_Type *mpu = (MPU_Type *)dev->base;

    mpu->CTRL =
            (privdef_en ? MPU_CTRL_PRIVDEFENA_Msk : 0) |
            (hfnmi_en   ? MPU_CTRL_HFNMIENA_Msk   : 0);

    mpu->CTRL |= MPU_CTRL_ENABLE_Msk;

    /* Enable MPU before next instruction */
    __DSB();
    __ISB();

    return MPU_ARMV6M_OK;
}


enum mpu_armv6m_error_t mpu_armv6m_disable(struct mpu_armv6m_dev_t *dev)
{
    MPU_Type *mpu = (MPU_Type *)dev->base;

    __DMB();

    /* Reset all fields as enable does full setup */
    mpu->CTRL = 0;

    __DSB();
    __ISB();

    return MPU_ARMV6M_OK;
}


enum mpu_armv6m_error_t mpu_armv6m_region_enable(
                                struct mpu_armv6m_dev_t *dev,
                                struct mpu_armv6m_region_cfg_t *region_cfg)
{
    MPU_Type *mpu = (MPU_Type *)dev->base;

    uint32_t region_size = region_cfg->region_limit - region_cfg->region_base;
    uint32_t ctrl_before;
    uint32_t base_cfg;
    uint32_t limit_cfg;
    int32_t log2_size = -1;

    /*FIXME : Add complete error checking */
    if ((region_cfg->region_base & ~MPU_RBAR_ADDR_Msk) != 0) {
        return MPU_ARMV6M_ERROR;
    }
    /* Check base alignment */
    if (region_cfg->region_base & (region_size - 1)) {
        return MPU_ARMV6M_ERROR;
    }
    /* size must be a power of 2 */
    if (region_size & (region_size - 1)) {
        return MPU_ARMV6M_ERROR;
    }
    if (region_size < MINIMUM_MPU_REGION_SIZE) {
        return MPU_ARMV6M_ERROR;
    }

    ctrl_before = mpu->CTRL;

    __DMB();

    mpu->CTRL = 0;

    mpu->RNR  = region_cfg->region_nr & MPU_RNR_REGION_Msk;

    /* This 0s the lower bits of the base address */
    base_cfg = region_cfg->region_base & MPU_RBAR_ADDR_Msk;

    mpu->RBAR = base_cfg;

    while (region_size >>= 1) log2_size++;
    limit_cfg = ((log2_size - 1) << MPU_RASR_SIZE_Pos) & MPU_RASR_SIZE_Msk;

    switch (region_cfg->attr_sh) {
    case MPU_ARMV6M_SH_STRONGLY_ORDERED_SHAREABLE:
        break;
    case MPU_ARMV6M_SH_DEVICE_SHAREABLE:
        limit_cfg |= MPU_RASR_B_Msk;
        break;
    case MPU_ARMV6M_SH_WRITE_THROUGH_NOT_SHAREABLE:
        limit_cfg |= MPU_RASR_C_Msk;
        break;
    case MPU_ARMV6M_SH_WRITE_THROUGH_SHAREABLE:
        limit_cfg |= MPU_RASR_C_Msk;
        limit_cfg |= MPU_RASR_S_Msk;
        break;
    case MPU_ARMV6M_SH_WRITE_BACK_NOT_SHAREABLE:
        limit_cfg |= MPU_RASR_C_Msk;
        limit_cfg |= MPU_RASR_B_Msk;
        break;
    case MPU_ARMV6M_SH_WRITE_BACK_SHAREABLE:
        limit_cfg |= MPU_RASR_C_Msk;
        limit_cfg |= MPU_RASR_B_Msk;
        limit_cfg |= MPU_RASR_S_Msk;
        break;
    }
    limit_cfg |= (region_cfg->attr_access << MPU_RASR_AP_Pos) & MPU_RASR_AP_Msk;
    limit_cfg |= (region_cfg->attr_exec << MPU_RASR_XN_Pos) & MPU_RASR_XN_Msk;

    limit_cfg |= MPU_RASR_ENABLE_Msk;

    mpu->RASR = limit_cfg;

    /* Restore main MPU control */
    mpu->CTRL = ctrl_before;

    /* Enable MPU before the next instruction */
    __DSB();
    __ISB();

    return MPU_ARMV6M_OK;
}


static void __mpu_disable_region(struct mpu_armv6m_dev_t *dev,
                                 uint32_t region_nr)
{

    MPU_Type *mpu = (MPU_Type *)dev->base;

    mpu->RNR  = region_nr & MPU_RNR_REGION_Msk;

    mpu->RBAR = 0;
    mpu->RASR = 0;
}


enum mpu_armv6m_error_t mpu_armv6m_region_disable(
                                struct mpu_armv6m_dev_t *dev,
                                uint32_t region_nr)
{

    MPU_Type *mpu = (MPU_Type *)dev->base;

    const uint32_t ctrl_before = mpu->CTRL;

    /*FIXME : Add complete error checking*/

    __DMB();

    mpu->CTRL = 0;

    __mpu_disable_region(dev, region_nr);

    /* Restore main MPU control */
    mpu->CTRL = ctrl_before;

    __DSB();
    __ISB();

    return MPU_ARMV6M_OK;
}

enum mpu_armv6m_error_t mpu_armv6m_clean(struct mpu_armv6m_dev_t *dev)
{
    MPU_Type *mpu = (MPU_Type *)dev->base;
    const uint32_t ctrl_before = mpu->CTRL;
    uint32_t i = (mpu->TYPE & MPU_TYPE_DREGION_Msk) >> MPU_TYPE_DREGION_Pos;

    __DMB();

    mpu->CTRL = 0;

    while (i > 0) {
        __mpu_disable_region(dev, i-1);
        i--;
    }

    /* Restore main MPU control */
    mpu->CTRL = ctrl_before;

    __DSB();
    __ISB();

    return MPU_ARMV6M_OK;

}
