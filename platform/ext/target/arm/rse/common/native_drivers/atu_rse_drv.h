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

#ifndef __ATU_RSE_DRV_H__
#define __ATU_RSE_DRV_H__

#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

#ifdef __cplusplus
extern "C" {
#endif

#if TFM_UNIQUE_ERROR_CODES == 1
#include "error_codes_mapping.h"
#else
#define ATU_ERROR_BASE 0x1u
#endif /* TFM_UNIQUE_ERROR_CODES */

/**
 * \brief Arm ATU error enumeration types
 */
enum atu_error_t {
    ATU_ERR_NONE = 0x0u,
    ATU_ERR_INVALID_REGION = ATU_ERROR_BASE,
    ATU_ERR_INVALID_LOGICAL_ADDRESS,
    ATU_ERR_INIT_REGION_INVALID_ADDRESS,
    ATU_ERR_INIT_REGION_INVALID_ARG,
    ATU_ERR_UNINIT_REGION_INVALID_ARG,
    /* Slot allocation related error */
    ATU_ERR_SLOT_NOT_AVAIL,
    /* Memory allocation related error */
    ATU_ERR_MEM_INIT,
    ATU_ERR_MEM_SEC_TYPE,
    ATU_ERR_MEM_SIZE_NOT_AVAILABLE,
    ATU_ERR_MEM_LOG_ADDR,
    ATU_ERR_MEM_INVALID_ARG,
    ATU_ERR_DYN_CFG_SAVE,
    ATU_ERR_DYN_CFG_CLEAR,
    /* Static configuration */
    ATU_ERR_STAT_CFG_OVRLP,
    ATU_ERR_STAT_CFG_COUNT,
    /* Unknown Error scenario */
    ATU_ERR_UNKNWON,
    ATU_ERR_FORCE_UINT_SIZE = UINT_MAX,
};

/**
 * \brief Allowed output bus attribute options for ATU region
 */
enum atu_roba_t {
    ATU_ROBA_PASSTHROUGH   = (0x0u),
    ATU_ROBA_RESERVED      = (0x1u),
    ATU_ROBA_SET_0         = (0x2u),
    ATU_ROBA_SET_1         = (0x3u),
};

/**
 * \brief ATU dynamic mapping error codes
 */
enum atu_map_sts_t {
    ATU_MAPPING_AVAIL = 0x0u,
    ATU_MAPPING_NOT_AVAIL,
};

/*
 * ATU Hardware Macro
*/
#define ATU_ATUBC_PS_OFF                4u
    /*!< ATU Build Configuration Register Page Size bit field offset */
#define ATU_ATUBC_PS_MASK               (0xFu << ATU_ATUBC_PS_OFF)
    /*!< ATU Build Configuration Register Page Size bit field mask */
#define ATU_ATUBC_RC_OFF                0u
    /*!< ATU Build Configuration Register Region Count bit field offset */
#define ATU_ATUBC_RC_MASK               (0x7u << ATU_ATUBC_RC_OFF)
    /*!< ATU Build Configuration Register Region Count bit field mask */
#define ATU_ATUIS_ME_OFF                0u
    /*!< ATU Interrupt Status Register Mismatch Error bit field offset */
#define ATU_ATUIS_ME_MASK               (0x1u << ATU_ATUIS_ME_OFF)
    /*!< ATU Interrupt Status Register Mismatch Error bit field mask */
#define ATU_ATUIE_ME_OFF                0u
    /*!< ATU Interrupt Enable Register Mismatch Error bit field offset */
#define ATU_ATUIE_ME_MASK               (0x1u << ATU_ATUIE_ME_OFF)
    /*!< ATU Interrupt Enable Register Mismatch Error bit field mask */
#define ATU_ATUIC_ME_OFF                0u
    /*!< ATU Interrupt Clear Register Mismatch Error bit field offset */
#define ATU_ATUIC_ME_MASK               (0x1u << ATU_ATUIC_ME_OFF)
    /*!< ATU Interrupt Clear Register Mismatch Error bit field mask */
#define ATU_ATUROBA_AXNSE_OFF           14u
    /*!< ATU ROBA Register AxNSE bit field offset */
#define ATU_ATUROBA_AXNSE_MASK          (0x3u << ATU_ATUROBA_AXNSE_OFF)
    /*!< ATU ROBA Register AxNSE bit field mask */
#define ATU_ATUROBA_AXCACHE3_OFF        12u
    /*!< ATU ROBA Register AxCACHE3 bit field offset */
#define ATU_ATUROBA_AXCACHE3_MASK       (0x3u << ATU_ATUROBA_AXCACHE3_OFF)
    /*!< ATU ROBA Register AxCACHE3 bit field mask */
#define ATU_ATUROBA_AXCACHE2_OFF        10u
    /*!< ATU ROBA Register AxCACHE2 bit field offset */
#define ATU_ATUROBA_AXCACHE2_MASK       (0x3u << ATU_ATUROBA_AXCACHE2_OFF)
    /*!< ATU ROBA Register AxCACHE2 bit field mask */
#define ATU_ATUROBA_AXCACHE1_OFF        8u
    /*!< ATU ROBA Register AxCACHE1 bit field offset */
#define ATU_ATUROBA_AXCACHE1_MASK       (0x3u << ATU_ATUROBA_AXCACHE1_OFF)
    /*!< ATU ROBA Register AxCACHE1 bit field mask */
#define ATU_ATUROBA_AXCACHE0_OFF        6u
    /*!< ATU ROBA Register AxCACHE0 bit field offset */
#define ATU_ATUROBA_AXCACHE0_MASK       (0x3u << ATU_ATUROBA_AXCACHE0_OFF)
    /*!< ATU ROBA Register AxCACHE0 bit field mask */
#define ATU_ATUROBA_AXPROT2_OFF         4u
    /*!< ATU ROBA Register AxPROT2 bit field offset */
#define ATU_ATUROBA_AXPROT2_MASK        (0x3u << ATU_ATUROBA_AXPROT2_OFF)
    /*!< ATU ROBA Register AxPROT2 bit field mask */
#define ATU_ATUROBA_AXPROT1_OFF         2u
    /*!< ATU ROBA Register AxPROT1 bit field offset */
#define ATU_ATUROBA_AXPROT1_MASK        (0x3u << ATU_ATUROBA_AXPROT1_OFF)
    /*!< ATU ROBA Register AxPROT1 bit field mask */
#define ATU_ATUROBA_AXPROT0_OFF         0u
    /*!< ATU ROBA Register AxPROT0 bit field offset */
#define ATU_ATUROBA_AXPROT0_MASK        (0x3u << ATU_ATUROBA_AXPROT0_OFF)
    /*!< ATU ROBA Register AxPROT0 bit field mask */

/*
 * Mask for entire output bus attributes to be configured for the ATU
 * region.
 */
#define ATU_REGION_ROBA_MASK (0xFFFFu)

/*! Macro to encode the output bus attributes */
#define ATU_ENCODE_ATTRIBUTES( \
    AXNSE_VAL, \
    AXCACHE3_VAL, \
    AXCACHE2_VAL, \
    AXCACHE1_VAL, \
    AXCACHE0_VAL, \
    AXPROT2_VAL, \
    AXPROT1_VAL, \
    AXPROT0_VAL) \
    (AXPROT0_VAL | (AXPROT1_VAL << ATU_ATUROBA_AXPROT1_OFF) | \
     (AXPROT2_VAL << ATU_ATUROBA_AXPROT2_OFF) | \
     (AXCACHE0_VAL << ATU_ATUROBA_AXCACHE0_OFF) | \
     (AXCACHE1_VAL << ATU_ATUROBA_AXCACHE1_OFF) | \
     (AXCACHE2_VAL << ATU_ATUROBA_AXCACHE2_OFF) | \
     (AXCACHE3_VAL << ATU_ATUROBA_AXCACHE3_OFF) | \
     (AXNSE_VAL << ATU_ATUROBA_AXNSE_OFF))

/*
 * Encode ATU region output bus attributes for accessing Root PAS
 */
#define ATU_ENCODE_ATTRIBUTES_ROOT_PAS \
    (ATU_ENCODE_ATTRIBUTES( \
        ATU_ROBA_SET_1, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0))

/*
 * Encode ATU region output bus attributes for accessing Secure PAS
 */
#define ATU_ENCODE_ATTRIBUTES_SECURE_PAS \
    (ATU_ENCODE_ATTRIBUTES( \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0))

/*
 * Encode ATU region output bus attributes for accessing Non-Secure PAS
 */
#define ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS \
    (ATU_ENCODE_ATTRIBUTES( \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_1, \
        ATU_ROBA_SET_0))

/*
 * Encode ATU region output bus attributes for accessing Realm PAS
 */
#define ATU_ENCODE_ATTRIBUTES_REALM_PAS \
    (ATU_ENCODE_ATTRIBUTES( \
        ATU_ROBA_SET_1, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_0, \
        ATU_ROBA_SET_1, \
        ATU_ROBA_SET_0))

/*
 * Calculates the Array count
 */
#define MAX_ARRAY_COUNT(x) (sizeof(x)/sizeof(x[0]))

/**
 * \brief Arm ATU device configuration structure
 */
struct atu_dev_cfg_t {
    const uintptr_t base;                         /*!< ATU base address */
};

/**
 * \brief Arm ATU device structure
 */
struct atu_dev_t {
    const struct atu_dev_cfg_t* const cfg;      /*!< ATU configuration */
};

/**
 * \brief ATU configuration request structure
 */
struct atu_region_map_t {
    uint64_t phys_addr;                         /*!< Physical address */
    uint32_t log_addr;                          /*!< Logical address */
    uint32_t size;                              /*!< Size to request */
    uint32_t out_bus_attr;                      /*!< Output bus attributes */
    uint8_t region_idx;                         /*!< ATU slot index */
    bool dynamically_allocate_logical_address;  /*!< Let the driver chose logical address */
};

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

/**
 * \brief Gets the number of ATU regions supported.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \return Returns region count
 *
 * \note This function doesn't check if dev is NULL.
 */
uint8_t get_supported_region_count(struct atu_dev_t* dev);

/**
 * \brief Enables the ATU region.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] region             ATU region number to be enabled
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t enable_atu_region(struct atu_dev_t* dev, uint8_t region);

/**
 * \brief Disables the ATU region.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] region             ATU region number to be disabled
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t disable_atu_region(struct atu_dev_t* dev, uint8_t region);

/**
 * \brief Check if Mismatch Error(ME) interrupt is waiting
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \return Returns bool, true if ME interrupt is waiting, false otherwise
 *
 * \note This function doesn't check if dev is NULL.
 */
bool me_interrupt_is_waiting(struct atu_dev_t* dev);

/**
 * \brief Enables the ATU Mismatch Error(ME) Interrupt.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \note This function doesn't check if dev is NULL.
 */
void enable_me_interrupt(struct atu_dev_t* dev);

/**
 * \brief Clears the ATU Mismatch Error(ME) Interrupt.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \note This function doesn't check if dev is NULL.
 */
void clear_me_interrupt(struct atu_dev_t* dev);

/**
 * \brief Gets the ATU Mismatch address.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 *
 * \return Returns the ATU Mismatch address.
 *
 * \note This function doesn't check if dev is NULL.
 */
uint32_t get_mismatch_address(struct atu_dev_t* dev);

/**
 * \brief Sets the ATU logical address start.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] address            start address
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_start_logical_address(struct atu_dev_t* dev,
                    uint32_t address, uint8_t region);

/**
 * \brief Sets the ATU logical address end.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] address            end address
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_end_logical_address(struct atu_dev_t* dev,
                    uint32_t address, uint8_t region);

/**
 * \brief Sets the ATU add value for translation.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] offset_address     offset address to calculate the add value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_add_value(struct atu_dev_t* dev,
                    uint64_t offset_address, uint8_t region);

/**
 * \brief Sets the ATU AXNSC.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axnsc(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXCACHE3.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axcache3(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXCACHE2.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axcache2(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXCACHE1.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axcache1(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXCACHE0.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axcache0(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXPROT2.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axprot2(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXPROT1.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axprot1(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU AXPROT0.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_axprot0(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region);

/**
 * \brief Sets the ATU General Purpose Register.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] val                value
 * \param[in] region             region number
 *
 * \return Returns error code as specified in \ref atu_error_t
 *
 * \note This function doesn't check if dev is NULL.
 */
enum atu_error_t set_gp_value(struct atu_dev_t* dev,
                    uint8_t val, uint8_t region);

/**
 * \brief Gets the ATU General Purpose Register.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] region             region number
 *
 * \return Returns the ATU GP value.
 *
 * \note This function doesn't check if dev is NULL.
 */
uint8_t get_gp_value(struct atu_dev_t* dev, uint8_t region);

/**
 * \brief Creates and enables an ATU region.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] region             ATU region number to be initialized
 * \param[in] log_addr           Logical address
 * \param[in] phys_addr          Physical address
 * \param[in] size               Region size
 *
 * \return Returns error code as specified in \ref atu_error_t
 */
enum atu_error_t atu_initialize_region(struct atu_dev_t *dev, uint8_t region,
                                       uint32_t log_addr, uint64_t phys_addr,
                                       uint32_t size);

/**
 * \brief Uninitializes an ATU region.
 *
 * \param[in] dev                ATU device struct \ref atu_dev_t
 * \param[in] region             ATU region number to be uninitialized
 *
 * \return Returns error code as specified in \ref atu_error_t
 */
enum atu_error_t atu_uninitialize_region(struct atu_dev_t *dev, uint8_t region);

/********************************************************************************
 * @brief API to initialize the ATU driver. Function to be called before any ATU operations
 *          in the hardware. Performs both static and dynamic initialization based on platform configuration
 *
 * @param[in] dev                 Pointer to the ATU hardware base register address
 * @param[in] atu_static_cfg      Static configuration array of the driver
 * @param[in] atu_static_cfg_cnt  Number of static configuration entries of the driver
 *
 * @return atu_error_t            On success ATU_ERR_NONE is returned, On failure
 *                                appropriate error code is returned
 */
enum atu_error_t atu_drv_init(struct atu_dev_t *dev, const struct atu_region_map_t atu_static_cfg[], const uint8_t atu_stat_cfg_cnt);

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

#ifdef UNIT_TEST
enum atu_error_t atu_static_cfg_init(struct atu_dev_t *dev, const struct atu_region_map_t *ptr_reg, const uint8_t stat_count);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __ATU_RSE_DRV_H__ */
