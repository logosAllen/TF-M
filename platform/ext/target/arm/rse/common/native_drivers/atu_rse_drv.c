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

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "atu_rse_drv.h"
#include "atu_rse_resource.h"
#include "atu_config.h"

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

static inline enum atu_error_t check_supported_region(struct atu_dev_t* dev, uint8_t region)
{
    if(region >= get_supported_region_count(dev))
        return ATU_ERR_INVALID_REGION;

    return ATU_ERR_NONE;
}

static enum atu_error_t _set_bus_attribute(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region, uint8_t shift)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->aturoba[region] = ((p_atu->aturoba[region] & ~(0x3u << shift)) |
                              (val << shift));

    return ATU_ERR_NONE;
}

#if (defined ATU_DYN_SLOT_COUNT) && (ATU_DYN_SLOT_COUNT > 0)
/********************************************************************************
 * @brief API to program Out bus attributes in single shot
 *
 * @param[in] dev       Pointer to ATU device structure
 * @param[in] val       Out bus attribute value
 * @param[in] region    ATU Region number
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
static enum atu_error_t _set_bus_attribute_all(struct atu_dev_t* dev, uint32_t val, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->aturoba[region] = (val & ATU_REGION_ROBA_MASK);

    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to get the Security type based on the Out bus attributes
 *          Based on AxPROT[1] value, security type is extracted
 *
 * @param[in] out_bus_attr  Out bus attribute value
 *
 * @return atu_log_type_t - Return Secure or Non-secure type
 *
 */
static enum atu_log_type_t get_sec_type(uint32_t out_bus_attr)
{
    uint32_t ax_prot1_val = ((out_bus_attr & ATU_ATUROBA_AXPROT1_MASK) >> ATU_ATUROBA_AXPROT1_OFF);

    /*
    AxNSE AxPROT[1] Security attribute
    0       0           Secure
    0       1           Non-secure
    1       0           Root
    1       1           Realm
    */
    if (ATU_ROBA_SET_0 == ax_prot1_val) {
        /*
         * If ax_prot1_val == 0b10, it would mean to secure access,
         * Other values are considered as non-secure access.
         */
        return ATU_LOG_ADDR_TYPE_SECURE;
    }
    else{
        return ATU_LOG_ADDR_TYPE_NON_SECURE;
    }
}

/********************************************************************************
 * @brief API to perform Dynamic configuration. Initialize the required data structure
 *      to perform any dynamic configuration in runtime
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
static enum atu_error_t atu_dyn_cfg_init(struct atu_dev_t *dev)
{
    /*
     * Initialize all the data structures required for dynamic configuration request
     * There are two resources that are actively managed, which are:
     * 1 - ATU slot - Call -> atu_slot_init()
     * 2 - ATU Logical address space - Call -> atu_mem_alloc_init()
     *
     */

    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;

    do {
        ret_sts = atu_slot_init(dev);

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        ret_sts = atu_mem_alloc_init(dev);

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

    } while (0);

    return ret_sts;
}
#endif

#if (defined ATU_STATIC_SLOT_COUNT) && (ATU_STATIC_SLOT_COUNT > 0)
/********************************************************************************
 * @brief API to check whether any two region overlap in the given region list
 *      Compares all the region and return the status.
 *
 * @param[in] region    Pointer to region list
 * @param[in] reg_count Number of regions in the list
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
static enum atu_error_t atu_check_addr_overlap(const struct atu_region_map_t *region, uint8_t reg_count)
{
    uint8_t idx_1 = 0, idx_2 = 0;
    uint32_t start_addr_1 = 0, start_addr_2 = 0, end_addr_1 = 0, end_addr_2 = 0;

    if(region == NULL || reg_count == 0) {
        return ATU_ERR_MEM_INVALID_ARG;
    }

    for (idx_1 = 0; idx_1 < reg_count; idx_1++) {
        if((region[idx_1].size == 0)
            || ((UINT32_MAX - region[idx_1].log_addr) < region[idx_1].size)){
            return ATU_ERR_MEM_INVALID_ARG;
        }
    }

    /*
     *         idx_1  idx_2
     *           V      V
     *      +-------+-------+-------+
     *      |    0  |   1   |   Max |
     *      +-------+-------+-------+
     */
    for (idx_1 = 0; idx_1 < (reg_count - 1); idx_1++) {

        for(idx_2 = idx_1 + 1; idx_2 < reg_count; idx_2++) {

            start_addr_1 = region[idx_1].log_addr;
            end_addr_1 = ((region[idx_1].log_addr + region[idx_1].size) - 1U );
            start_addr_2 = region[idx_2].log_addr;
            end_addr_2 = ((region[idx_2].log_addr + region[idx_2].size) - 1U );

            /*
             * Validate whether two address regions overlap
             */
            if ((start_addr_1 <= end_addr_2) && (start_addr_2 <= end_addr_1)) {
                return ATU_ERR_STAT_CFG_OVRLP;
            }
        }
    }

    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to perform static configuration. Initialize the ATU hardware
 *      based on the region configuration available in the static configuration
 *      structure
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
#ifdef UNIT_TEST
enum atu_error_t atu_static_cfg_init(struct atu_dev_t *dev, const struct atu_region_map_t *ptr_reg, const uint8_t stat_count)
#else
static enum atu_error_t atu_static_cfg_init(struct atu_dev_t *dev, const struct atu_region_map_t *ptr_reg, const uint8_t stat_count)
#endif
{
    uint8_t idx = 0;
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;

    do {

        if(stat_count > ATU_STATIC_SLOT_COUNT) {
            ret_sts = ATU_ERR_STAT_CFG_COUNT;
            break;
        }

        ret_sts = atu_check_addr_overlap(ptr_reg, stat_count);

        if (ret_sts != ATU_ERR_NONE) {
            break;
        }

        for(idx = 0; idx < stat_count; idx++) {
            /*
             * Pass each entry of static configuration to ATU intialize
             */
            ret_sts = atu_initialize_region(dev, (idx + ATU_STATIC_SLOT_START), ptr_reg[idx].log_addr, ptr_reg[idx].phys_addr, ptr_reg[idx].size);

            if (ret_sts != ATU_ERR_NONE) {
                break;
            }

            ret_sts = _set_bus_attribute_all(dev, ptr_reg[idx].out_bus_attr, (idx + ATU_STATIC_SLOT_START));

            if(ATU_ERR_NONE != ret_sts) {
                break;
            }

        }
    } while (0);

    return ret_sts;
}

/********************************************************************************
 * @brief API to perform static configuration De Initialization. Un-Initialize the ATU hardware
 *      based on the static region count
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
static enum atu_error_t atu_static_cfg_deinit(struct atu_dev_t* dev, const uint8_t stat_count)
{
    uint8_t idx = 0;
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;

    do {

        if(atu_stat_count > ATU_STATIC_SLOT_COUNT) {
            ret_sts = ATU_ERR_STAT_CFG_COUNT;
            break;
        }

        for(idx = 0; idx < atu_stat_count; idx++) {
            /*
             * Pass each entry of static configuration to ATU unintialize
             */
            ret_sts = atu_uninitialize_region(dev, (idx + ATU_STATIC_SLOT_START));

            if (ret_sts != ATU_ERR_NONE) {
                break;
            }
        }
    } while (0);

    return ret_sts;
}
#endif

uint16_t get_page_size(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return (uint16_t)(0x1u << ATU_GET_ATUPS(p_atu));
}

uint8_t get_supported_region_count(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return (uint8_t)(0x1u << (p_atu->atubc & ATU_ATUBC_RC_MASK));
}

enum atu_error_t enable_atu_region(struct atu_dev_t* dev, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->atuc |= (1u << region);

    return ATU_ERR_NONE;
}

enum atu_error_t disable_atu_region(struct atu_dev_t* dev, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->atuc &= ~(1u << region);

    return ATU_ERR_NONE;
}

bool me_interrupt_is_waiting(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return (bool)(p_atu->atuis & ATU_ATUIS_ME_MASK);
}

void enable_me_interrupt(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    p_atu->atuie |= ATU_ATUIE_ME_MASK;
}

void clear_me_interrupt(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    p_atu->atuic |= ATU_ATUIC_ME_MASK;
}

uint32_t get_mismatch_address(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return p_atu->atuma;
}

enum atu_error_t set_start_logical_address(struct atu_dev_t* dev,
                    uint32_t address, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    uint8_t ps = ATU_GET_ATUPS(p_atu);

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    /* The value stored in this field is the start logical address
     * right shifted by the value of the PS */
    p_atu->atursla[region] = (address >> ps);

    return ATU_ERR_NONE;
}

enum atu_error_t set_end_logical_address(struct atu_dev_t* dev,
                    uint32_t address, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    uint8_t ps = ATU_GET_ATUPS(p_atu);

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    /* The end page should be greater than or equal to the start page */
    if((address >> ps) < p_atu->atursla[region])
        return ATU_ERR_INVALID_LOGICAL_ADDRESS;

    /* The value stored in this field is the start logical address
     * right shifted by the value of the PS */
    p_atu->aturela[region] = (address >> ps);

    return ATU_ERR_NONE;
}

enum atu_error_t set_add_value(struct atu_dev_t* dev,
                    uint64_t offset_address, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->aturav_l[region] = (uint32_t)(offset_address);

    p_atu->aturav_m[region] = (uint32_t)(offset_address >> 32);

    return ATU_ERR_NONE;
}

enum atu_error_t set_axnsc(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXNSE_OFF);
}

enum atu_error_t set_axcache3(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXCACHE3_OFF);
}

enum atu_error_t set_axcache2(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXCACHE2_OFF);
}

enum atu_error_t set_axcache1(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXCACHE1_OFF);
}

enum atu_error_t set_axcache0(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXCACHE0_OFF);
}

enum atu_error_t set_axprot2(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXPROT2_OFF);
}

enum atu_error_t set_axprot1(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXPROT1_OFF);
}

enum atu_error_t set_axprot0(struct atu_dev_t* dev,
                    enum atu_roba_t val, uint8_t region)
{
    return _set_bus_attribute(dev, val, region, ATU_ATUROBA_AXPROT0_OFF);
}

enum atu_error_t set_gp_value(struct atu_dev_t* dev,
                    uint8_t val, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->aturgp[region] = (uint32_t)val;

    return ATU_ERR_NONE;
}

uint8_t get_gp_value(struct atu_dev_t* dev, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return (uint8_t)(p_atu->aturgp[region] & 0xFF);
}

enum atu_error_t atu_initialize_region(struct atu_dev_t *dev, uint8_t region,
                                       uint32_t log_addr, uint64_t phys_addr,
                                       uint32_t size)
{
    enum atu_error_t err;
    struct _atu_reg_map_t* p_atu;
    uint8_t ps;
    uint32_t end_log_addr;
    uint64_t add_value;

    if (dev == NULL) {
        /* Invalid parameters */
        return ATU_ERR_INIT_REGION_INVALID_ARG;
    }

    p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    ps = ATU_GET_ATUPS(p_atu);

    if (log_addr > UINT32_MAX - (size - 1)) {
        return ATU_ERR_INIT_REGION_INVALID_ARG;
    }

    end_log_addr = log_addr + size - 1;
    add_value = (phys_addr - log_addr) >> ps;

    if ((phys_addr & ((1 << ps) - 1)) != 0 || (log_addr & ((1 << ps) - 1)) != 0
         || (size & ((1 << ps) - 1)) != 0) {
        return ATU_ERR_INIT_REGION_INVALID_ADDRESS;
    }

    err = set_start_logical_address(dev, log_addr, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    err = set_end_logical_address(dev, end_log_addr, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    err = set_add_value(dev, add_value, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    err = enable_atu_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    return ATU_ERR_NONE;
}

enum atu_error_t atu_uninitialize_region(struct atu_dev_t *dev, uint8_t region)
{
    enum atu_error_t err;

    if (dev == NULL) {
        /* Invalid parameters */
        return ATU_ERR_UNINIT_REGION_INVALID_ARG;
    }

    err = disable_atu_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    return ATU_ERR_NONE;
}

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
enum atu_error_t atu_drv_init(struct atu_dev_t *dev, const struct atu_region_map_t atu_static_cfg[], const uint8_t atu_stat_cfg_cnt)
{
    enum atu_error_t ret_sts = ATU_ERR_NONE;

    do {
        if (dev == NULL) {
            ret_sts = ATU_ERR_INIT_REGION_INVALID_ARG;
            break;
        }

#if (defined ATU_STATIC_SLOT_COUNT) && (ATU_STATIC_SLOT_COUNT > 0)
        /*
         * STATIC configuration Initialization
         * - Guarded by Macro
         */
        if(atu_stat_cfg_cnt > 0) {
            ret_sts = atu_static_cfg_init(dev, atu_static_cfg, atu_stat_cfg_cnt);

            if(ATU_ERR_NONE != ret_sts) {
                break;
            }
        }
#endif

#if (defined ATU_DYN_SLOT_COUNT) && (ATU_DYN_SLOT_COUNT > 0)
        /*
         * DYNAMIC configuration Initialization
         * - Guarded by Macro
         */
        ret_sts = atu_dyn_cfg_init(dev);

#endif
    } while (0);

    return ret_sts;
}

/********************************************************************************
 * @brief API to De-initialize the ATU driver
 *
 * @param[in] dev                 Pointer to the ATU hardware base register address
 * @param[in] atu_static_cfg_cnt  Number of static configuration entries of the driver
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_drv_deinit(struct atu_dev_t* dev, const uint8_t atu_static_cfg_cnt)
{
    enum atu_error_t ret_sts = ATU_ERR_NONE;

    do {

#if (defined ATU_STATIC_SLOT_COUNT) && (ATU_STATIC_SLOT_COUNT > 0)
        /*
         * STATIC configuration De-Initialization
         * - Guarded by Macro
         */
        if(atu_static_cfg_cnt > 0) {
            ret_sts = atu_static_cfg_deinit(dev, atu_static_cfg_cnt);

            if(ATU_ERR_NONE != ret_sts) {
                break;
            }
        }

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }
#endif

#if (defined ATU_DYN_SLOT_COUNT) && (ATU_DYN_SLOT_COUNT > 0)
        /*
         * DYNAMIC configuration De-Initialization
         * - Guarded by Macro
         */
        ret_sts = atu_resource_deinit();
#endif

        /*
         * Clear the ATU base address in the global data structure
         * for the ATU driver
         */

        dev = NULL;

    } while (0);

    return ret_sts;
}

#if (defined ATU_DYN_SLOT_COUNT) && (ATU_DYN_SLOT_COUNT > 0)
/********************************************************************************
 * @brief API to create a new dynamic mapping based on the address request
 *
 * @param[in] dev       Pointer to the ATU hardware base register address
 * @param[in] addr_req  Pointer with address request info
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_map_addr(struct atu_dev_t* dev, struct atu_region_map_t* addr_req)
{
    /*
     * 1 Check whether the requested region and its configuration is already mapped
     *  - If it is already available, then return the logical address
     *  - Else, check whether we can create a new mapping
     *
     * 2 Create new mapping
     *  - request ATU resource manager with physical addr, size, region attributes
     * 2.1 Check and allocate a ATU slot - Call -> atu_slot_alloc()
     *  - Checks whether atleast one slot available
     *  - Return success or failure, based on slot availability
     *  - If slot allocation success, move to next step
     *  - Else, Return ERROR
     *
     * 2.2 Check and allocate a logical address space - Call -> atu_mem_alloc_addr(size, sec_type)
     *  - Check whether a memory chunk available for the requested security type
     *  - Return success or failure, based on memory chunk availability
     *  - If memory allocation success, move to next step
     *  - Else, Return ERROR
     *
     * 2.3 Initialize the ATU hardware
     *  - Initialize the region to the ATU hardware
     */

    uint32_t log_addr = 0, page_aligned_size = 0;
    uint8_t dyn_slot_idx = 0;
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;
    enum atu_log_type_t sec_type = ATU_LOG_ADDR_TYPE_MAX;
    struct atu_region_map_t dyn_cfg = {0};

    do {

        /* Validate the input arguments */
        if(addr_req == NULL) {
            ret_sts = ATU_ERR_MEM_INVALID_ARG;
            break;
        }

        if(addr_req->size == 0) {
            ret_sts = ATU_ERR_MEM_INVALID_ARG;
            break;
        }

        if(ATU_MAPPING_AVAIL == atu_check_mapping(addr_req)) {
            /*
             * We have existing mapping with same address request range.
             * Return the retrieved logical address and slot id to the requested driver
             */
            ret_sts = ATU_ERR_NONE;
            break;
        }

        ret_sts = atu_slot_alloc(&dyn_slot_idx);
        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        /*
         * Extract the security type (secure/non-secure) from out bus attributes
         */
        sec_type = get_sec_type(addr_req->out_bus_attr);

        ret_sts = atu_mem_alloc_addr(addr_req->size, dyn_slot_idx, sec_type, &log_addr, &page_aligned_size);

        if(ATU_ERR_NONE != ret_sts) {
            /*
             * Release the blocked ATU slot, if the subsequent memory allocation step failed
             */
            atu_slot_free(dyn_slot_idx);
            break;
        }

        /* The client let's the driver to choose an optimal address */
        if(addr_req->dynamically_allocate_logical_address) {
            addr_req->log_addr = log_addr;
            addr_req->size = page_aligned_size;
        }

        addr_req->region_idx = (ATU_DYN_SLOT_START + dyn_slot_idx);
        ret_sts = atu_initialize_region(dev, addr_req->region_idx, addr_req->log_addr, addr_req->phys_addr, addr_req->size);
        if(ATU_ERR_NONE != ret_sts) {
            /*
             * Release the blocked ATU slot, if the atu initialize step failed
             */
            atu_slot_free(dyn_slot_idx);
            break;
        }

        ret_sts = _set_bus_attribute_all(dev, addr_req->out_bus_attr, addr_req->region_idx);
        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        /*
         * Store the ATU Mapped configuration
         * - Use page aligned size to store the configuration
         */
        memcpy(&dyn_cfg, addr_req, sizeof(struct atu_region_map_t));
        dyn_cfg.size = page_aligned_size;

        ret_sts = atu_save_config(dyn_slot_idx, &dyn_cfg);
    } while (0);

    return ret_sts;
}

/********************************************************************************
 * @brief API to free the ATU region which has already been mapped dynamically
 *
 * @param[in] dev       Pointer to the ATU hardware base register address
 * @param[in] log_addr  corresponding Logical address to release the mapping
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_free_addr(struct atu_dev_t* dev, uint32_t log_addr)
{
    /*
    - Get the atu slot index where the logical address is initialized
    - If success, Call - atu_slot_free( index )
        - If success, Call - atu_mem_free ( log_addr)
               - If success, Call - atu_uninitialize_region () -> Un-initialize the ATU hardware region

            - Else, ERROR: atu_uninit error
        - Else, ERROR: atu_mem_free error
    - Else, ERROR: atu_slot_free error
    - Return appropriate status

    */

    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;
    uint8_t dyn_slot_idx = 0xFF, atu_slot_idx = 0xFF;

    do {
        ret_sts = get_dyn_cfg_slot_idx(log_addr, &dyn_slot_idx);

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        if(dyn_slot_idx > ATU_DYN_SLOT_COUNT) {
            ret_sts = ATU_ERR_STAT_CFG_COUNT;
            break;
        }

        atu_slot_idx = dyn_slot_idx + ATU_DYN_SLOT_START;
        ret_sts = atu_uninitialize_region(dev, atu_slot_idx);

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        ret_sts = atu_slot_free(dyn_slot_idx);

        if(ATU_ERR_NONE != ret_sts) {
            break;
        }

        ret_sts = atu_clear_config(dyn_slot_idx);

    } while (0);

    return ret_sts;
}
#endif
