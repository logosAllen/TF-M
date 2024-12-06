/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PLATFORM_DCU_H__
#define __PLATFORM_DCU_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NUM_OF_DCU_REG 4
#define DCU_LOCK_REG0_VALUE 0xFFFFFFFF
#define DCU_LOCK_REG1_VALUE 0xFFFFFFFF
#define DCU_LOCK_REG2_VALUE 0xFFFFFFFF
#define DCU_LOCK_REG3_VALUE 0xFFFFFFFF

/**
 * \brief Applies permissions to the DCU registers
 *
 * \param[in] permissions_mask Pointer to the DCU values to apply.
 *
 * \return 0 on success, non-zero on error.
 */
int32_t tfm_plat_apply_debug_permissions(uint8_t *permissions_mask);

/**
 * \brief Locks the Debug Control Unit so that debug permissions cannot
 *        be altered anymore.
 *
 * \return 0 on success, non-zero on error.
 */
int32_t tfm_plat_lock_dcu(void);

#ifdef __cplusplus
}
#endif

#endif /* __PLATFORM_DCU_H__ */
