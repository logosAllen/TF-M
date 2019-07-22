/*
 * Copyright (c) 2017-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __MPU_ARMV6M_DRV_H__
#define __MPU_ARMV6M_DRV_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PRIVILEGED_DEFAULT_ENABLE 1
#define HARDFAULT_NMI_ENABLE      1

struct mpu_armv6m_dev_t {
    const uint32_t base;
};

enum mpu_armv6m_error_t {
    MPU_ARMV6M_OK,
    MPU_ARMV6M_ERROR
};

enum mpu_armv6m_attr_exec_t {
    MPU_ARMV6M_XN_EXEC_OK,
    MPU_ARMV6M_XN_EXEC_NEVER
};

enum mpu_armv6m_attr_access_t {
    MPU_ARMV6M_AP_NO_ACCESS,
    MPU_ARMV6M_AP_RW_PRIV_ONLY,
    MPU_ARMV6M_AP_RW_PRIV_RO_UNPRIV,
    MPU_ARMV6M_AP_RW_PRIV_UNPRIV,
    MPU_ARMV6M_AP_RESERVED,
    MPU_ARMV6M_AP_RO_PRIV_ONLY,
    MPU_ARMV6M_AP_RO_PRIV_UNPRIV
};

enum mpu_armv6m_attr_shared_t {
    MPU_ARMV6M_SH_STRONGLY_ORDERED_SHAREABLE,
    MPU_ARMV6M_SH_DEVICE_SHAREABLE,
    MPU_ARMV6M_SH_WRITE_THROUGH_NOT_SHAREABLE,
    MPU_ARMV6M_SH_WRITE_THROUGH_SHAREABLE,
    MPU_ARMV6M_SH_WRITE_BACK_NOT_SHAREABLE,
    MPU_ARMV6M_SH_WRITE_BACK_SHAREABLE
};

struct mpu_armv6m_region_cfg_t {
    uint32_t region_nr;
    uint32_t region_base;
    uint32_t region_limit;
    enum mpu_armv6m_attr_exec_t     attr_exec;
    enum mpu_armv6m_attr_access_t   attr_access;
    enum mpu_armv6m_attr_shared_t   attr_sh;
};


/**
 * \brief Enable MPU
 *
 * \param[in] dev            MPU device \ref mpu_armv6m_dev_t
 * \param[in] privdef_en     privilege default region 1:enable 0:disable
 * \param[in] hfnmi_en       mpu for hard fault & nmi  1:enable 0:disable
 *
 * \return Error code \ref mpu_armv6m_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */

enum mpu_armv6m_error_t mpu_armv6m_enable(struct mpu_armv6m_dev_t *dev,
                                          uint32_t privdef_en,
                                          uint32_t hfnmi_en);

/**
 * \brief Disable MPU
 *
 * \param[in] dev            MPU device \ref mpu_armv6m_dev_t
 *
 * \return Error code \ref arm_mpu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum mpu_armv6m_error_t mpu_armv6m_disable(struct mpu_armv6m_dev_t *dev);

/**
 * \brief Disable MPU and clean all regions
 *
 * \param[in] dev            MPU device \ref mpu_armv6m_dev_t
 *
 * \return Error code \ref arm_mpu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum mpu_armv6m_error_t mpu_armv6m_clean(struct mpu_armv6m_dev_t *dev);

/**
 * \brief Enable MPU Region
 *
 * \param[in] dev            MPU device \ref mpu_armv6m_dev_t
 * \param[in] region_cfg     MPU region config \ref mpu_armv6m_region_cfg_t
 *
 * \return Error code \ref arm_mpu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum mpu_armv6m_error_t mpu_armv6m_region_enable(
                                struct mpu_armv6m_dev_t *dev,
                                struct mpu_armv6m_region_cfg_t *region_cfg);

/**
 * \brief Disable MPU Region
 *
 * \param[in] dev            MPU device \ref mpu_armv6m_dev_t
 * \param[in] region_nr            Region number
 *
 * \return Error code \ref arm_mpu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum mpu_armv6m_error_t mpu_armv6m_region_disable(
                                struct mpu_armv6m_dev_t *dev,
                                uint32_t region_nr);

#ifdef __cplusplus
}
#endif

#endif /* __MPU_ARMV6M_DRV_H__ */
