/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "atu_rse_drv.h"
#include "fatal_error.h"

static enum atu_error_t enable_atu_region(struct atu_dev_t* dev, uint8_t region)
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

static enum atu_error_t disable_atu_region(struct atu_dev_t* dev, uint8_t region)
{
    struct _atu_reg_map_t* p_atu = (struct _atu_reg_map_t*)dev->cfg->base;
    enum atu_error_t err;

    err = check_supported_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    p_atu->atuc &= ~(1u << region);

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

static enum atu_error_t set_start_logical_address(struct atu_dev_t* dev,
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

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

static enum atu_error_t set_end_logical_address(struct atu_dev_t* dev,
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
    if((address >> ps) < p_atu->atursla[region]) {
        FATAL_ERR(ATU_ERR_INVALID_LOGICAL_ADDRESS);
        return ATU_ERR_INVALID_LOGICAL_ADDRESS;
    }

    /* The value stored in this field is the start logical address
     * right shifted by the value of the PS */
    p_atu->aturela[region] = (address >> ps);

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

static enum atu_error_t set_add_value(struct atu_dev_t* dev,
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

enum atu_error_t atu_initialize_region(struct atu_dev_t *dev, uint8_t region,
                                       uint32_t log_addr, uint64_t phys_addr,
                                       uint32_t size)
{
    enum atu_error_t ret_sts;
    struct _atu_reg_map_t* p_atu;
    uint8_t ps;
    uint32_t end_log_addr;
    uint64_t add_value;

    if (dev == NULL) {
        /* Invalid parameters */
        FATAL_ERR(ATU_ERR_INIT_REGION_INVALID_ARG);
        return ATU_ERR_INIT_REGION_INVALID_ARG;
    }

    p_atu = (struct _atu_reg_map_t*)dev->cfg->base;

    ps = ATU_GET_ATUPS(p_atu);

    if (log_addr > UINT32_MAX - (size - 1)) {
        FATAL_ERR(ATU_ERR_INIT_REGION_INVALID_ARG);
        return ATU_ERR_INIT_REGION_INVALID_ARG;
    }

    end_log_addr = log_addr + size - 1;
    add_value = (phys_addr - log_addr) >> ps;

    if ((phys_addr & ((1 << ps) - 1)) != 0 || (log_addr & ((1 << ps) - 1)) != 0
         || (size & ((1 << ps) - 1)) != 0) {
        FATAL_ERR(ATU_ERR_INIT_REGION_INVALID_ARG);
        return ATU_ERR_INIT_REGION_INVALID_ADDRESS;
    }

    ret_sts = set_start_logical_address(dev, log_addr, region);
    if (ret_sts != ATU_ERR_NONE) {
        return ret_sts;
    }

    ret_sts = set_end_logical_address(dev, end_log_addr, region);
    if (ret_sts != ATU_ERR_NONE) {
        return ret_sts;
    }

    ret_sts = set_add_value(dev, add_value, region);
    if (ret_sts != ATU_ERR_NONE) {
        return ret_sts;
    }

    ret_sts = enable_atu_region(dev, region);
    if (ret_sts != ATU_ERR_NONE) {
        return ret_sts;
    }

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}

enum atu_error_t atu_uninitialize_region(struct atu_dev_t *dev, uint8_t region)
{
    enum atu_error_t err;

    if (dev == NULL) {
        /* Invalid parameters */
        FATAL_ERR(ATU_ERR_UNINIT_REGION_INVALID_ARG);
        return ATU_ERR_UNINIT_REGION_INVALID_ARG;
    }

    err = disable_atu_region(dev, region);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    NONFATAL_ERR(ATU_ERR_NONE);
    return ATU_ERR_NONE;
}
