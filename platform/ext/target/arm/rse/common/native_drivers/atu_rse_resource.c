/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/********************** Include Files **********************************/
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "atu_rse_resource.h"
#include "atu_rse_drv.h"
#include "atu_config.h"
#include "fatal_error.h"

#if (defined ATU_DYN_SLOT_COUNT) && (ATU_DYN_SLOT_COUNT > 0)

/************************ Defines **************************************/

/************************ Enums ****************************************/

/************************ Typedefs *************************************/

/************************ Global Data **********************************/

/*
 * Global structure to store the context of memory bank
 * Number of atu memory bank context depends on the Security type (Secure/Non-Secure)
 */
static struct atu_bank_ctx_t atu_bank_ctx[ATU_LOG_ADDR_TYPE_MAX];
/*
 * Tracks the available dynamic slot. Each bit refers to the dynamic slot index.
 * The slot index may not be directly related to ATU slot index.
 * ATU slot index is calculated based on the Dynamic slot start index
 * eg. atu slot index = dyn_slot_start + dyn_slot_index
 * atu_slot_index = 8 + 3 = 11
 * [31:0] = If Bit index, 1 - slot available, 0 - not available
 */
static uint32_t dyn_slot_avail_sts = 0;

/************* Private function prototype ******************************/

/********************************************************************************
 * @brief Calculate log2 rounded up
 *  - log(0)  => 0
 *  - log(1)  => 0
 *  - log(2)  => 1
 *  - log(3)  => 2
 *  - log(4)  => 2
 *  - log(5)  => 3
 *        :      :
 *  - log(16) => 4
 *  - log(32) => 5
 *
 * @param[in] value     Input value to compute
 *
 * @return Log 2 (value)
 *
 */
static inline uint8_t log2_bitwise(uint32_t value)
{
    uint8_t result = 0;
    value = value >> 1;
    while (value) {
        result++;
        value = value >> 1;
    }
    return result;
}

/********************************************************************************
 * @brief API to return bank index which can hold the requested size
 *          Each bank index can hold a value based on below calculation
 *          bank_align = 4Kb
 *          idx = 0; Bank size = 2^0 x 4KB = 4KB
 *          idx = 1; Bank size = 2^1 x 4KB = 8KB
 *          idx = 2; Bank size = 2^2 x 4KB = 16KB
 *          Find the best bank index based on the size parameter
 *
 * @param[in] size      Size to fit in the bank
 * @param[in] bank_align    Size alignment for the bank
 *
 * @return Returns the best fit bank index
 *
 */
static uint8_t find_bank_idx(uint32_t size, uint32_t bank_align)
{
    uint32_t bank_width = 0;
    uint8_t bank_idx = 0;

    if (size == 0 || bank_align == 0)
        return 0;

    bank_width = (size + bank_align - 1) / bank_align;

    if (bank_width <= 1)
        return 0;

    /* Calculate leading zeroes with 32-bit intrinsic function */
    bank_idx = 32 - __builtin_clz(bank_width - 1);

    return bank_idx;
}

/********************************************************************************
 * @brief API to find maximum bank that could be created.
 *      Based on the Total memory size (mem_size), memory alignment (mem_align)
 *      and number of parts to split (mem_chunk_parts), the function finds how many bank could
 *      be created/supported.
 *
 * @param[in] mem_size          Total memory size available
 * @param[in] mem_align         Memory alignment
 * @param[in] mem_chunk_parts   Number of required memory chunk
 *
 * @return Returns the max bank count that could be supported
 *
 */
static uint8_t get_bank_cnt_max(uint32_t mem_size, uint16_t mem_align, uint8_t mem_chunk_parts)
{
    uint8_t ret_bank_cnt = 0;
    uint32_t temp_val = 0;

    /*
     * Validate the input arguments
     */
    if ((mem_size == 0) || (mem_align == 0) || (mem_chunk_parts == 0)) {
        ret_bank_cnt = 0;
        return ret_bank_cnt;
    }

    /*
     * Bank_cnt = (log₂(( Total available size / ( mem_chunk_parts * mem_align )) + 1 )
     */
    temp_val = ((mem_size / (mem_chunk_parts * mem_align)) + 1);
    ret_bank_cnt = log2_bitwise(temp_val);

    return ret_bank_cnt;
}

/********************************************************************************
 * @brief API to get the Logical address space size based on the security type
 *
 * @param[in] sec_type      Security type (secure/non-secure)
 *
 * @return Returns the (Sec/Non-Sec) logical address size
 *
 */
static inline uint32_t get_log_addr_size(enum atu_log_type_t sec_type)
{
    if (ATU_LOG_ADDR_TYPE_NON_SECURE == sec_type) {
        NONFATAL_ERR(ATU_DYN_NON_SEC_LOG_ADDR_SIZE);
        return ATU_DYN_NON_SEC_LOG_ADDR_SIZE;
    }
    else if (ATU_LOG_ADDR_TYPE_SECURE == sec_type) {
        NONFATAL_ERR(ATU_DYN_SEC_LOG_ADDR_SIZE);
        return ATU_DYN_SEC_LOG_ADDR_SIZE;
    }
    else {
        return 0;
    }
}

/********************************************************************************
 * @brief API to get the Logical address start value based on the security type
 *
 * @param[in] sec_type      Security type (secure/non-secure)
 *
 * @return Returns the (Sec/Non-Sec) logical address start
 *
 */
static inline uint32_t get_log_addr_start(enum atu_log_type_t sec_type)
{
    if (ATU_LOG_ADDR_TYPE_NON_SECURE == sec_type) {
        NONFATAL_ERR(ATU_DYN_NON_SEC_LOG_ADDR_START);
        return ATU_DYN_NON_SEC_LOG_ADDR_START;
    }
    else if (ATU_LOG_ADDR_TYPE_SECURE == sec_type) {
        NONFATAL_ERR(ATU_DYN_SEC_LOG_ADDR_START);
        return ATU_DYN_SEC_LOG_ADDR_START;
    }
    else {
        return 0;
    }
}

/********************************************************************************
 * @brief API to get the logical address of a region
 *
 * @param[in]  dev      device
 * @param[in]  region   defines which region's data to read
 * @param[out] address  logical address of the region
 *
 * @return Returns whether error occured
 *
 */
static enum atu_error_t get_start_logical_address(struct atu_dev_t* dev,
                    uint8_t region, uint32_t* address)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    uint8_t ps = ATU_GET_ATUPS(p_atu);

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    *address = p_atu->atursla[region] << ps;

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to get the size of a region
 *
 * @param[in]  dev      device
 * @param[in]  region   defines which region's data to read
 * @param[out] size     size of the region
 *
 * @return Returns whether error occured
 *
 */
static enum atu_error_t get_region_size(struct atu_dev_t* dev,
                    uint8_t region, uint32_t* size)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    uint8_t ps = ATU_GET_ATUPS(p_atu);

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    *size = ((p_atu->aturela[region] - p_atu->atursla[region]) << ps) + 1;

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to get the offset of the pysical region
 *
 * @param[in]  dev      device
 * @param[in]  region   defines which region's data to read
 * @param[out] offset   size of the region
 *
 * @return Returns whether error occured
 *
 */
static enum atu_error_t get_add_value(struct atu_dev_t* dev,
                    uint8_t region, uint64_t* offset)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    *offset = ((uint64_t)p_atu->aturav_m[region] << 32) | p_atu->aturav_l[region];

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to get the bus attributes of a region
 *
 * @param[in] dev       Pointer to ATU device structure
 * @param[in] val       Out bus attribute value
 * @param[in] region    ATU Region number
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
static enum atu_error_t get_bus_attributes(struct atu_dev_t* dev, uint8_t region, uint32_t* val)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    *val = p_atu->aturoba[region] & ATU_REGION_ROBA_MASK;

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

uint8_t get_supported_region_count(struct atu_dev_t* dev)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    return (uint8_t)(0x1u << (p_atu->atubc & ATU_ATUBC_RC_MASK));
}

enum atu_error_t check_supported_region(struct atu_dev_t* dev, uint8_t region)
{
    if(region >= get_supported_region_count(dev)) {
        FATAL_ERR(ATU_ERR_INVALID_REGION);
        return ATU_ERR_INVALID_REGION;
    }

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to initialize the ATU Slot management
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_init(struct atu_dev_t* dev)
{
    /*
     * Set the number of bits in the atu availability status based on max atu slot available.
     */
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;
    uint8_t hw_avail_count = 0;
    uint8_t dyn_slot_count = ATU_DYN_SLOT_COUNT;

    hw_avail_count = get_supported_region_count(dev);

    if ((ATU_DYN_SLOT_START > hw_avail_count) ||
        ((ATU_DYN_SLOT_START + ATU_DYN_SLOT_COUNT) > hw_avail_count)) {
        ret_sts = ATU_ERR_SLOT_NOT_AVAIL;
    }
    else {
        dyn_slot_avail_sts = ((1 << dyn_slot_count) - 1);
        ret_sts = ATU_ERR_NONE;
    }

    return ret_sts;
}

/********************************************************************************
 * @brief API to check and if available blocks a ATU slot for dynamic mapping
 *
 * @param[in] slot_idx      Pointer to store the slot index, if slot is available
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_alloc(uint8_t* slot_idx)
{
    uint8_t idx = 0;
    uint8_t mask_value = 0;
    uint32_t temp_sts = 0;
    enum atu_error_t ret_sts = ATU_ERR_SLOT_NOT_AVAIL;
    /*
    * Iterate over the atu slot availability status
    *
    * - Bit shift from zero to Max available atu slot
    *     - If bit is set to 1 - then return that ATU slot, set the return status success
    *    - If bit is set to 0 - check the next index
    * If we get any atu slot index, write the value to the pointer requested
    * Else, Return failure
    */

    if (dyn_slot_avail_sts == 0) {
        ret_sts = ATU_ERR_SLOT_NOT_AVAIL;
        *slot_idx = 0xFF;
    }
    else {
        temp_sts = dyn_slot_avail_sts;
        for(idx = 0; idx < (ATU_DYN_SLOT_COUNT); idx++) {
            mask_value = ((temp_sts >> idx) & 1);
            if (mask_value == 1) {
                ret_sts = ATU_ERR_NONE;
                dyn_slot_avail_sts &= (~(1 << idx));
                *slot_idx = idx;
                break;
            }
        }
    }
    return ret_sts;
}

/********************************************************************************
 * @brief API to free the ATU slot index and add it back to available list
 *
 * @param[in] idx       ATU slot index to free
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 */
enum atu_error_t atu_slot_free(uint8_t idx)
{
    /*
     * Set the relevant index bit in the availability status variable
     */
    enum atu_error_t ret_sts = ATU_ERR_SLOT_NOT_AVAIL;

    if (idx < ATU_DYN_SLOT_COUNT) {
        dyn_slot_avail_sts = dyn_slot_avail_sts | ( 1 << idx );
        ret_sts = ATU_ERR_NONE;
    }

    return ret_sts;
}

/********************************************************************************
 * @brief API to Initialize Memory allocation management structure
 *
 * Entire Logical address space is splited into multiple bank for efficient
 * management of logical address
 *
 * ATU Logical address memory management
 *
 * Bank index (n)              0           1                   2
 * Bank increment (2 ^ n)      1           2                   4
 * Multiples of the bank(kb)   4           4                   4
 *
 * Total mem (KB)              4           8                   16
 * Supported size (KB)         1 to 4KB    (4KB + 1 to 8KB)    (8KB +1 to 16KB)
 *
 * ATU slot / Memory chunk parts = 6
 *
 * Bank index      0       1       2       3
 * mem chunk   ------------------------------------
 *     0       |  4kb  |  8kb  |  16kb  |  ......
 *             --------------------------
 *     1       |  4kb  |  8kb  |  16kb  |  ......
 *             --------------------------
 *     2       |  4kb  |  8kb  |  16kb  |  ......
 *             --------------------------
 *     3       |  4kb  |  8kb  |  16kb  |  ......
 *             --------------------------
 *     4       |  4kb  |  8kb  |  16kb  |  ......
 *             --------------------------
 *     5       |  4kb  |  8kb  |  16kb  |  ......
 *             ------------------------------------
 *
 * @param[in] dev       Pointer to ATU device structure
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_mem_alloc_init(struct atu_dev_t* dev)
{
    /*
     * 1. Clear the dynamic configuration data structure to zero
     * 2. Clear the atu bank context data structure to zero
     * 3. Based on Dynamic configuration logical address size,
     *      derive maximum number bank count and maximum bank size
     */

    struct atu_bank_ctx_t* cur_atu_bank_ctx = NULL;
    enum atu_log_type_t sec_type = ATU_LOG_ADDR_TYPE_MAX;
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;

    memset(atu_bank_ctx, 0, sizeof(atu_bank_ctx));

    for(sec_type = ATU_LOG_ADDR_TYPE_NON_SECURE; sec_type < ATU_LOG_ADDR_TYPE_MAX; sec_type++) {

        cur_atu_bank_ctx = &atu_bank_ctx[sec_type];

        cur_atu_bank_ctx->mem_start = get_log_addr_start(sec_type);
        cur_atu_bank_ctx->mem_size = get_log_addr_size(sec_type);

        cur_atu_bank_ctx->mem_chunk_parts = ATU_DYN_SLOT_COUNT;
        cur_atu_bank_ctx->bank_align = get_page_size(dev);
        cur_atu_bank_ctx->bank_cnt_max = get_bank_cnt_max(cur_atu_bank_ctx->mem_size,
                                        cur_atu_bank_ctx->bank_align,
                                        cur_atu_bank_ctx->mem_chunk_parts);

        if (cur_atu_bank_ctx->bank_cnt_max > 0) {
            /*
             * Maximum size of the bank supported = (((2^ (Bank count max - 1) * ( bank alignment))
             */
            cur_atu_bank_ctx->bank_size_max =
                ((1 << (cur_atu_bank_ctx->bank_cnt_max - 1)) * (cur_atu_bank_ctx->bank_align));

            ret_sts = ATU_ERR_NONE;
        }
        else {
            cur_atu_bank_ctx->bank_size_max = 0;
            ret_sts = ATU_ERR_MEM_INIT;
            break;
        }
    }
    return ret_sts;
}

/********************************************************************************
 * @brief API to check and block a logical address, if available.
 *          Based on the requested size and security type, checks whether any
 *          memory bank available to hold the size requested. If available, returns
 *          the logical address, else Returns error
 *
 * @param[in] req_size          Required logical address space
 * @param[in] slot_idx          dynamic slot index
 * @param[in] sec_type          Secure / Non-secure logical address space
 * @param[in] log_addr          Pointer to store the logical address, on success
 * @param[in] aligned_bank_size Pointer to store the aligned memory size, on success
 *
 * @return atu_error_t  On success, ATU_ERR_NONE is returned.
 *                      On failure, appropriate error code is returned.
 *
 */
enum atu_error_t atu_mem_alloc_addr(uint32_t req_size, uint8_t slot_idx,
                                    enum atu_log_type_t sec_type, uint32_t* log_addr,
                                    uint32_t *aligned_bank_size)
{
    /*
    - Initialize the local variables
    - Validate the input argument
    - Load the relevant memory chunk context based on security type (sec_type)
    - Check, If the requested size is greater than the largest chunk
        - Return ERROR
    - Else
        - Go to next step
    - Find the bank memory offset
    - Return the logical address
    */

    uint32_t temp_var = 0;
    uint32_t bank_offset = 0;
    uint32_t temp_log_addr = 0;
    uint32_t temp_bank_size = 0;
    uint8_t bank_align_bits = 0;
    uint8_t req_bank_idx = 0;
    enum atu_error_t ret_sts = ATU_ERR_UNKNWON;
    struct atu_bank_ctx_t* cur_bank = NULL;

    /* Validate the input arg */
    if(sec_type >= ATU_LOG_ADDR_TYPE_MAX) {
        NONFATAL_ERR(ATU_ERR_MEM_SEC_TYPE);
        return ATU_ERR_MEM_SEC_TYPE;
    }

    cur_bank = &atu_bank_ctx[sec_type];
    bank_align_bits = log2_bitwise(cur_bank->bank_align);

    if((req_size == 0) || (req_size > cur_bank->bank_size_max)) {
        FATAL_ERR(ATU_ERR_MEM_SIZE_NOT_AVAILABLE);
        return ATU_ERR_MEM_SIZE_NOT_AVAILABLE;
    }

    req_bank_idx = find_bank_idx(req_size, cur_bank->bank_align);
    temp_var = (cur_bank->mem_chunk_parts * ((1 << req_bank_idx) - 1)) ;
    bank_offset = (temp_var + (slot_idx * (1 << req_bank_idx))) << (bank_align_bits);

    temp_log_addr = cur_bank->mem_start + bank_offset;
    temp_bank_size = ((1 << req_bank_idx) << bank_align_bits);

    if((temp_log_addr < cur_bank->mem_start) ||
        ((temp_log_addr + temp_bank_size) > (cur_bank->mem_start + cur_bank->mem_size))) {
        FATAL_ERR(ATU_ERR_MEM_LOG_ADDR);
        return ATU_ERR_MEM_LOG_ADDR;
    }

    *aligned_bank_size = temp_bank_size;
    *log_addr = temp_log_addr;

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

/********************************************************************************
 * @brief API to check whether requested physical address region already mapped
 *
 * @param[in] dev           Pointer to the ATU hardware base register address
 * @param[in] addr_req      Pointer holding the address request
 *
 * @return atu_map_sts_t    Returns Mapping available or not status
 *
 */
enum atu_error_t atu_check_mapping(struct atu_dev_t* dev, struct atu_region_map_t* addr_req)
{
    enum atu_error_t atu_err = ATU_ERR_NONE;
    uint8_t idx = 0;
    uint32_t addr_off = 0;
    uint64_t start_addr_1 = 0;
    uint64_t start_addr_2 = 0;
    uint64_t end_addr_1 = 0;
    uint64_t end_addr_2 = 0;
    uint32_t out_bus_attr_1 = 0;
    enum atu_error_t ret_sts = ATU_MAPPING_NOT_AVAIL;
    uint32_t bit_map = (1 << ATU_DYN_SLOT_COUNT) - 1;

    /*
     * atu dynamic region []
     *          idx
     *           V
     *      +--------------------+-------+-------+
     *      |    0               |   1   |   Max |
     *      +--------------------+-------+-------+
     *      ^                    ^
     * start_addr_1        end_addr_1
     *
     * addr_req
     *       +-------------------+
     *       |                   |
     *       +-------------------+
     *       ^                   ^
     *    start_addr_2      end_addr_2
     */

    if(dyn_slot_avail_sts == bit_map){
        return ret_sts;
    }

    for(idx = 0; idx < ATU_DYN_SLOT_COUNT; idx ++) {

        if(((dyn_slot_avail_sts >> idx) & 1) == 1){
            continue;
        }

        atu_err = get_add_value(dev, idx, &start_addr_1);
        if(ATU_ERR_NONE != atu_err) {
            FATAL_ERR(ATU_MAPPING_NOT_AVAIL);
            return ATU_MAPPING_NOT_AVAIL;
        }

        atu_err = get_region_size(dev, idx, &end_addr_1);
        if(ATU_ERR_NONE != atu_err) {
            FATAL_ERR(ATU_MAPPING_NOT_AVAIL);
            return ATU_MAPPING_NOT_AVAIL;
        }

        atu_err = get_bus_attributes(dev, idx, &out_bus_attr_1);
        if(ATU_ERR_NONE != atu_err) {
            FATAL_ERR(ATU_MAPPING_NOT_AVAIL);
            return ATU_MAPPING_NOT_AVAIL;
        }

        if(end_addr_1 != 0 || start_addr_1 != 0) {
            end_addr_1 += start_addr_1 - 1;
        }
        else {
            end_addr_1 = 0;
        }

        start_addr_2 = addr_req->phys_addr;

        if((addr_req->phys_addr == 0) && (addr_req->size == 0)){
            end_addr_2 = 0;
        }
        else{
            end_addr_2 = ((addr_req->phys_addr + addr_req->size) - 1U);
        }

        if (out_bus_attr_1 == addr_req->out_bus_attr) {

            if(start_addr_1 <= start_addr_2) {

                /* The requested area fits the found one it can be used */
                if((end_addr_2 <= end_addr_1) && (start_addr_2 <= end_addr_2)) {
                    addr_off = start_addr_2 - start_addr_1;

                    atu_err = get_start_logical_address(dev, idx, &addr_req->log_addr);
                    addr_req->log_addr += addr_off;

                    if(ATU_ERR_NONE != atu_err) {
                        FATAL_ERR(ATU_MAPPING_NOT_AVAIL);
                        return ATU_MAPPING_NOT_AVAIL;
                    }
                    addr_req->region_idx = idx;
                    return ATU_MAPPING_AVAIL;
                }

                /*
                 * If the requested address starts in an existing area, but the requested size is
                 * to huge, the area needs to be increased if possible. addr_req contains the start
                 * address of the found region and the increased size.
                 */
                if(start_addr_2 <= end_addr_1) {
                    addr_req->log_addr = start_addr_1;
                    addr_req->size += (start_addr_2 - start_addr_1);
                    return ATU_MAPPING_TOO_SMALL;
                }
            }
        }
    }

    return ret_sts;
}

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
enum atu_error_t get_dyn_cfg_slot_idx(struct atu_dev_t* dev, uint32_t log_addr, uint8_t* slot_idx)
{
    uint8_t idx = 0;
    enum atu_error_t ret_sts = ATU_ERR_INVALID_LOGICAL_ADDRESS;
    uint32_t logical_address;
    uint32_t size;
    *slot_idx = 0xFF;

    for(idx = ATU_DYN_SLOT_START; idx < ATU_DYN_SLOT_START + ATU_DYN_SLOT_COUNT; idx++) {
        ret_sts = get_start_logical_address(dev, idx, &logical_address);
        if(ATU_ERR_NONE != ret_sts) {
            return ret_sts;
        }

        ret_sts = get_region_size(dev, idx, &size);
        if(ATU_ERR_NONE != ret_sts) {
            return ret_sts;
        }

        if ((log_addr >= logical_address) &&
             (log_addr < (logical_address + size))) {
            /* For loop indexing protects from underflow */
            *slot_idx = idx - ATU_DYN_SLOT_START;
            ret_sts = ATU_ERR_NONE;
            break;
        }
    }
    return ret_sts;
}


/********************************************************************************
 * @brief API to de-initialize the data structure for ATU resource allocation
 *
 * @return atu_error_t  ATU_ERR_NONE is returned.
 */
enum atu_error_t atu_resource_deinit(void)
{
    enum atu_error_t ret_sts = ATU_ERR_NONE;

    /*
     * Initialize internal data structure to zero
     */
    dyn_slot_avail_sts = 0;

    memset(atu_bank_ctx, 0, sizeof(atu_bank_ctx));

    return ret_sts;
}
#endif
