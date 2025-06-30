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

#define ATU_GET_ATUPS(atu_base) (                                     \
    (uint8_t)(((atu_base)->atubc & ATU_ATUBC_PS_MASK) >> ATU_ATUBC_PS_OFF))

/**
 * \brief ATU register map structure
 */
struct _atu_reg_map_t {
    volatile uint32_t atubc;
                /*!< Offset: 0x000 (R/ ) ATU Build Configuration Register */
    volatile uint32_t atuc;
                /*!< Offset: 0x004 (R/W) ATU Configuration Register */
    volatile uint32_t atuis;
                /*!< Offset: 0x008 (R/ ) ATU Interrupt Status Register */
    volatile uint32_t atuie;
                /*!< Offset: 0x00C (R/W) ATU Interrupt Enable Register */
    volatile uint32_t atuic;
                /*!< Offset: 0x010 (R/W) ATU Interrupt Clear Register */
    volatile uint32_t atuma;
                /*!< Offset: 0x014 (R/ ) ATU Mismatched Address Register */
    volatile uint32_t reserved_0[2];   /*!< Offset: 0x018-0x01C Reserved */
    volatile uint32_t atursla[32];
                /*!< Offset: 0x020 (R/W) ATU Region Start Logical Address n
                 *                       Register */
    volatile uint32_t aturela[32];
                /*!< Offset: 0x0A0 (R/W) ATU Region End Logical Address n
                 *                       Register */
    volatile uint32_t aturav_l[32];
                /*!< Offset: 0x120 (R/W) ATU Region Add Value Low n Register */
    volatile uint32_t aturav_m[32];
                /*!< Offset: 0x1A0 (R/W) ATU Region Add Value High n Register */
    volatile uint32_t aturoba[32];
                /*!< Offset: 0x220 (R/W) ATU Region Output Bus Attributes n
                 *                       Register */
    volatile uint32_t aturgp[32];
                /*!< Offset: 0x2A0 (R/W) ATU Region General Purpose n
                 *                       Register */
    volatile uint32_t reserved_1[811]; /*!< Offset: 0x320-0xFCC Reserved */
    volatile uint32_t pidr4;
                /*!< Offset: 0xFD0 (R/ ) Peripheral ID 4 */
    volatile uint32_t reserved_2[2];   /*!< Offset: 0xFD4-0xFDC Reserved */
    volatile uint32_t pidr0;
                /*!< Offset: 0xFE0 (R/ ) Peripheral ID 0 */
    volatile uint32_t pidr1;
                /*!< Offset: 0xFE4 (R/ ) Peripheral ID 1 */
    volatile uint32_t pidr2;
                /*!< Offset: 0xFE8 (R/ ) Peripheral ID 2 */
    volatile uint32_t pidr3;
                /*!< Offset: 0xFEC (R/ ) Peripheral ID 3 */
    volatile uint32_t cidr0;
                /*!< Offset: 0xFF0 (R/ ) Component ID 0 */
    volatile uint32_t cidr1;
                /*!< Offset: 0xFF4 (R/ ) Component ID 1 */
    volatile uint32_t cidr2;
                /*!< Offset: 0xFF8 (R/ ) Component ID 2 */
    volatile uint32_t cidr3;
                /*!< Offset: 0xFFC (R/ ) Component ID 3 */
};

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

// TODO
uint8_t get_supported_region_count(struct atu_dev_t* dev);

// TODO
enum atu_error_t check_supported_region(struct atu_dev_t* dev, uint8_t region);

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
 * @param[in] dev           Pointer to the ATU hardware base register address
 * @param[in] addr_req      Pointer holding the address request
 *
 * @return atu_map_sts_t    Returns Mapping available or not status
 *
 */
enum atu_map_sts_t atu_check_mapping(struct atu_dev_t* dev, struct atu_region_map_t* addr_req);

/********************************************************************************
 * @brief API to get the dynamic slot index based on input logical address
 *
 * @param[in] dev           Pointer to ATU device structure
 * @param[in] log_addr      Logical address to free the mapping
 * @param[in] slot_idx      Pointer to store the dynamic slot idx, if we get a logical
 *                          address match
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t get_dyn_cfg_slot_idx(struct atu_dev_t* dev, uint32_t log_addr, uint8_t* slot_idx);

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
