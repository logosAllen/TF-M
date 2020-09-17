/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_ISOLATION_H__
#define __TFM_HAL_ISOLATION_H__

#include <stddef.h>
#include <stdint.h>
#include "tfm_hal_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Memory access attributes */
#define TFM_HAL_ACCESS_EXECUTABLE       (1UL << 0)
#define TFM_HAL_ACCESS_READABLE         (1UL << 1)
#define TFM_HAL_ACCESS_WRITABLE         (1UL << 2)
#define TFM_HAL_ACCESS_UNPRIVILEGED     (1UL << 3)
#define TFM_HAL_ACCESS_DEVICE           (1UL << 4)
#define TFM_HAL_ACCESS_NS               (1UL << 5)

/* Commonly used memory access modes */
#define TFM_HAL_ACCESS_MODE_ALL_PRIVILEGE_RW (TFM_HAL_ACCESS_UNPRIVILEGED |\
                                              TFM_HAL_ACCESS_READABLE |\
                                              TFM_HAL_ACCESS_WRITABLE)
#define TFM_HAL_ACCESS_MODE_ALL_PRIVILEGE_RO (TFM_HAL_ACCESS_UNPRIVILEGED |\
                                              TFM_HAL_ACCESS_READABLE)
#define TFM_HAL_ACCESS_MODE_PRIVILEGED_RW    (TFM_HAL_ACCESS_READABLE |\
                                              TFM_HAL_ACCESS_WRITABLE)
#define TFM_HAL_ACCESS_MODE_PRIVILEGED_RO    (TFM_HAL_ACCESS_READABLE)

/* Isolation region */
struct isolation_region_t {
    uintptr_t start; /* start address */
    uintptr_t end;   /* end address */
    uint32_t attr;  /* access attribute */
};

/**
 * \brief  This API sets up the isolation boundary between the SPE and the NSPE.
 *
 * \return TFM_HAL_SUCCESS - the isolation boundary is set up.
 *         TFM_HAL_ERROR_GENERIC - the isolation boundary setup failed.
 */
enum tfm_hal_status_t tfm_hal_set_up_spe_boundary(void);

/**
 * \brief  Initializes the isolation hardwares of SPE
 *         Clears any existing isolations regions
 *
 * \return TFM_HAL_SUCCESS - initialization finished
 *         TFM_HAL_ERROR_GENERIC - error occurred
 */
enum tfm_hal_status_t tfm_hal_isolation_init(void);

/**
 * \brief  Updates the memory access permissions to set up isolation boundaries
           inside the SPE such as PSA RoT isolation boundary and Partition
           isolation boundary.
 *
 * \param[in]   regions - The list of the isolation regions to be set up.
 * \param[in]   cnt - The count of the ``regions`` list.
 * \param[in]   idx_start - The start index of regions to update.
 * \param[in]   idx_end - The end index of regions to update.
 *
 * \return TFM_HAL_SUCCESS - The memory access has set up.
 *         TFM_HAL_ERROR_INVALID_INPUT - Invalid input such as limit < base
 *         TFM_HAL_ERROR_MAX_VALUE - The input parameter idx exceeds the
 *                                   supported number of memories regions
 *         TFM_HAL_ERROR_GENERIC - Any other errors occurred.
 */
enum tfm_hal_status_t tfm_hal_update_memory_access(
                                       const struct isolation_region_t *regions,
                                       uint32_t cnt,
                                       uint32_t idx_start,
                                       uint32_t idx_end);

/**
 * \brief  This API checks if the memory region defined by base and size
 *         has the given atrributes - attr.
 *         The attrubites can include NSPE access, privileged mode, and
 *         read-write permissions.
 *
 * \param[in]   base - The base address of the region.
 *              size - The size of the region.
 *              attr - The memory access attrubites.
 *
 * \return TFM_HAL_SUCCESS - The memory region has the access permissions.
 *         TFM_HAL_ERROR_MEM_FAULT - The memory region has not the access
 *                                   permissions.
 *         TFM_HAL_ERROR_INVALID_INPUT - Invalid inputs.
 *         TFM_HAL_ERROR_GENERIC - An error occurred.
 */
enum tfm_hal_status_t tfm_hal_memory_has_access(uintptr_t base,
                                                size_t size,
                                                uint32_t attr);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_ISOLATION_H__ */
