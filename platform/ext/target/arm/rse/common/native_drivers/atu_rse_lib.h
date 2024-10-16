/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATU_RSE_LIB_H__
#define __ATU_RSE_LIB_H__

#include <stdint.h>
#include "atu_rse_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief ATU logical address space security types
 */
enum atu_log_type_t {
    ATU_LOG_ADDR_TYPE_NON_SECURE,
    ATU_LOG_ADDR_TYPE_SECURE,
    ATU_LOG_ADDR_TYPE_MAX
};

/**
 * \brief ATU logical address space bank context
 */
struct atu_bank_ctx_t {
    uint8_t bank_cnt_max;           /*!< Maximum bank count supported */
    uint32_t bank_size_max;         /*!< Maximum bank size supported */
    uint16_t bank_align;            /*!< Bank alignment required based on ATU page size */
    uint8_t mem_chunk_parts;        /*!< Number of parts in each bank (Dynamic ATU slot count) */
    uint32_t mem_start;             /*!< Memory start - logical address start */
    uint32_t mem_size;              /*!< Total Memory size - logical address space size */
};

#ifdef UNIT_TEST
enum atu_error_t atu_static_cfg_init(struct atu_dev_t *dev, const struct atu_region_map_t *ptr_reg,
                                     const uint8_t stat_count);
#endif

/**
 * \brief Gets the ATU page size.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \return Returns page size in bytes
 *
 * \note This function doesn't check if dev is NULL.
 */
uint16_t get_page_size(struct atu_dev_t* dev);

/********************************************************************************
 * @brief API to initialize the ATU driver. Function to be called before any ATU operations
 *        in the hardware. Performs both static and dynamic initialization based on platform
 *        configuration.
 *
 * @param[in] dev                 Pointer to the ATU hardware base register address
 * @param[in] atu_static_cfg      Static configuration array of the driver
 * @param[in] atu_static_cfg_cnt  Number of static configuration entries of the driver
 *
 * @return atu_error_t            On success ATU_ERR_NONE is returned, On failure
 *                                appropriate error code is returned
 */
enum atu_error_t atu_drv_init(struct atu_dev_t *dev, const struct atu_region_map_t atu_static_cfg[],
                              const uint8_t atu_stat_cfg_cnt);

/********************************************************************************
 * @brief API to De-initialize the ATU driver
 *
 * @param[in] dev                 Pointer to the ATU hardware base register address
 * @param[in] atu_static_cfg_cnt  Number of static configuration entries of the driver
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_drv_deinit(struct atu_dev_t* dev, const uint8_t atu_static_cfg_cnt);

/********************************************************************************
 * @brief API to create a new dynamic mapping based on the address request
 *
 * @param[in] dev       Pointer to the ATU hardware base register address
 * @param[in] addr_req  Pointer with address request info
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_map_addr(struct atu_dev_t* dev, struct atu_region_map_t* addr_req);

/********************************************************************************
 * @brief API to free the ATU region which has already been mapped dynamically
 *
 * @param[in] dev       Pointer to the ATU hardware base register address
 * @param[in] log_addr  corresponding Logical address to release the mapping
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_free_addr(struct atu_dev_t* dev, uint32_t log_addr);

/*
 * atu_map_addr and atu_free_addr declaration are intentionally added without depending
 * on the dynamic slots to avoid warnings. ATU configuration macroes are provided by the
 * user in a custom header, thus the preprocessor can not evaluate it in this file.
 * With conditionless declaration the caller will acess these functions and receive
 * linking error if the dynamic part of the library is disabled.
 */

#ifdef __cplusplus
}
#endif

#endif /* __ATU_RSE_LIB_H__ */
