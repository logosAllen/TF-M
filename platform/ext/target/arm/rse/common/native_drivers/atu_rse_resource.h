/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * \file atu_rse_drv.h
 * \brief Driver for Arm Address Translation Unit (ATU).
 */

#ifndef __ATU_RSE_RESOURCE_H__
#define __ATU_RSE_RESOURCE_H__

#include <stdint.h>
#include <stdbool.h>
#include <limits.h>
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

/********************************************************************************
 * @brief API to initialize the ATU Slot management
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_init(struct atu_dev_t *dev);

/********************************************************************************
 * @brief API to check and if available blocks a ATU slot for dynamic mapping
 *
 * @param[in] slot_idx      Pointer to store the slot index, if slot is available
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_alloc( uint8_t *slot_idx);

/********************************************************************************
 * @brief API to free the ATU slot index and add it back to available list
 *
 * @param[in] idx       ATU slot index to free
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_free( uint8_t idx);


/********************************************************************************
 * @brief API to Initialize Memory allocation management structure
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_mem_alloc_init(struct atu_dev_t *dev);

/********************************************************************************
 * @brief API to check and block a logical address, if available.
 *          Based on the requested size and security type, checks whether any
 *          memory bank available to hold the size requested. If available, returns
 *          the logical address, else Returns error
 *
 * @param[in] req_size      Required logical address space
 * @param[in] slot_idx      dynamic slot index
 * @param[in] sec_type      Secure / Non-secure logical address space
 * @param[in] log_addr      Pointer to store the logical address, on successful memory allocation
 * @param[in] aligned_bank_size Pointer to store the aligned memory size, on successful memory allocation
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_mem_alloc_addr(uint32_t req_size, uint8_t slot_idx,
                                enum atu_log_type_t sec_type, uint32_t *log_addr, uint32_t *aligned_bank_size);

/********************************************************************************
 * @brief API to check whether requested physical address region already mapped
 *
 * @param[in] addr_req      Pointer holding the address request
 *
 * @return atu_map_sts_t    Returns Mapping available or not status
 *
 */
enum atu_map_sts_t atu_check_mapping(struct atu_region_map_t *addr_req);

/********************************************************************************
 * @brief API to save the atu region configuration.
 *
 * @param[in] slot_idx      dynamic slot to store the atu configuration
 * @param[in] atu_region    Pointer holding the atu region configuration
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_save_config(uint8_t slot_idx, struct atu_region_map_t *atu_region);

/********************************************************************************
 * @brief API to clear the existing atu region configuration stored
 *
 * @param[in] slot_idx      dynamic slot index to clear the atu configuration
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_clear_config(uint8_t slot_idx);

/********************************************************************************
 * @brief API to get the dynamic slot index based on input logical address
 *
 * @param[in] log_addr      Logical address to free the mapping
 * @param[in] slot_idx      Pointer to store the dynamic slot idx, if we get a logical
 *                          address match
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t get_dyn_cfg_slot_idx(uint32_t log_addr, uint8_t *slot_idx);

/********************************************************************************
 * @brief API to de-initialize the data structure for ATU resource allocation
 *
 * @return atu_error_t  ATU_ERR_NONE is returned.
 */
enum atu_error_t atu_resource_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* __ATU_RSE_RESOURCE_H__ */
