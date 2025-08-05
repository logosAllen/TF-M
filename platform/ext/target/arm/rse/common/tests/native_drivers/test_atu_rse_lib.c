/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

/* framework headers */
#include "rse_test_common.h"
#include "test_atu_rse_common.h"

/* device header */
#include "atu_config.h"
#include "atu_rse_lib.h"

static const struct atu_region_map_t test_atu_regions_static[] =
{
    /* Dummy slot 0*/
    {
        .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
        .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
        .size = ATU_DUMMY_SLOT_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
    /* Dummy slot 1*/
    {
        .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 1 * ATU_DUMMY_OFFSET,
        .log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 1 * ATU_DUMMY_OFFSET,
        .size = ATU_DUMMY_SLOT_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
    },
    /* Dummy slot 2*/
    {
        .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 2 * ATU_DUMMY_OFFSET,
        .log_addr = (ATU_DUMMY_SLOT_LOG_ADDR + 2 * ATU_DUMMY_OFFSET),
        .size = 3 * ATU_DUMMY_SLOT_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
    },
};

const uint8_t test_atu_stat_count = sizeof(test_atu_regions_static)/sizeof(test_atu_regions_static[0]);

static void test_natdrv_atu_drv_init_null_dev( struct test_result_t *ret )
{
    enum atu_error_t err = atu_drv_init(NULL, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ARG, "Expected atu driver initialization null device error");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_init_config_errors( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    /* Set number of regions to 2, so there are too many static slots */
    regmap.atubc = (ATU_BC_RESET_VALUE & 0xFF0) | 0x001;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Not enough slots");

    set_default_register_values();

    /* Set number of regions to 4, so there are enough static slots */
    regmap.atubc = (ATU_BC_RESET_VALUE & 0xFF0) | 0x002;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_SLOT_NOT_AVAIL,
        "Enough slots for static, but net enought for dynamic config");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_init_static_count_overflow( struct test_result_t *ret )
{
    enum atu_error_t err;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, ATU_STATIC_SLOT_COUNT + 1);
    TEST_ASSERT(err == ATU_ERR_STAT_CFG_COUNT, "Not enough slots");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_init_ok( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected atu driver initialization success");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_deinit_null_dev( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected atu driver initialization success");

    err = atu_drv_deinit(NULL, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_UNINIT_REGION_INVALID_ARG,
        "Expected atu driver deinitialization null device error");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_deinit_static_count_overflow( struct test_result_t *ret )
{
    enum atu_error_t err;

    err = atu_drv_deinit(&ATU_DEV_S_TEST, ATU_STATIC_SLOT_COUNT + 1);
    TEST_ASSERT(err == ATU_ERR_STAT_CFG_COUNT, "Not enough slots");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_deinit_ok( struct test_result_t *ret )
{
    enum atu_error_t err;
    uint32_t expected_atuc;
    uint32_t expected_atursla;
    uint32_t bit_mask;
    uint8_t ps;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    expected_atuc = ATU_C_RESET_VALUE;
    expected_atursla = 0x0;
    bit_mask = ((0x1 << ATU_DYN_SLOT_COUNT) -1 ) << ATU_DYN_SLOT_START;
    ps = ATU_GET_ATUPS(&regmap);
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.dynamically_allocate_logical_address = true;

    TEST_ASSERT(regmap.atuc == ATU_C_RESET_VALUE, "Expected ATUC register to be reseted");

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected atu driver initialization success");

    err = atu_drv_deinit(&ATU_DEV_S_TEST, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected atu driver deinitialization success");
    TEST_ASSERT(regmap.atuc == ATU_C_RESET_VALUE, "Expected ATUC register to be reseted");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_drv_init_addr_overlap_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_overlap[] =
    {
        /* Dummy slot 0*/
        {
            .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
            .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
            .size = ATU_DUMMY_SLOT_SIZE,
            .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
        },
        /* Dummy slot 1*/
        {
            .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 1 * ATU_DUMMY_OFFSET,
            .log_addr = ATU_DUMMY_SLOT_LOG_ADDR - ATU_DUMMY_SLOT_SIZE,
            .size = 3 * ATU_DUMMY_SLOT_SIZE,
            .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
        },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_overlap, 2);
    TEST_ASSERT(err == ATU_ERR_STAT_CFG_OVRLP,
        "Expected overlapping regions while initializing atu driver");
}

static void test_natdrv_atu_map_addr_null_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    uint32_t bit_mask;

    bit_mask = ((0x1 << ATU_DYN_SLOT_COUNT) -1 ) << ATU_DYN_SLOT_START;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    err = atu_map_addr(&ATU_DEV_S_TEST, NULL);
    TEST_ASSERT(err == ATU_ERR_MEM_INVALID_ARG,
        "Expected invalid argument error while mapping address");
    TEST_ASSERT((regmap.atuc & bit_mask) == ATU_C_RESET_VALUE, "ATUC register wrong value");
}

static void test_natdrv_atu_map_addr_size_higher_than_range_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;
    uint32_t bit_mask;

    bit_mask = ((0x1 << ATU_DYN_SLOT_COUNT) -1 ) << ATU_DYN_SLOT_START;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DYN_NON_SEC_LOG_ADDR_SIZE;
    addr_req.dynamically_allocate_logical_address = true;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_MEM_SIZE_NOT_AVAILABLE, "Expected mapping address error");
    TEST_ASSERT((regmap.atuc & bit_mask) == ATU_C_RESET_VALUE, "ATUC register wrong value");
}

static void test_natdrv_atu_map_addr_size_lower_than_page_size_ok( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;
    uint64_t expected_size;
    uint8_t ps;

    set_default_register_values();

    ps = ATU_GET_ATUPS(&regmap);
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.dynamically_allocate_logical_address = true;
    addr_req.size = 1 << (ps-1);
    expected_size = 1;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful driver initialization");

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful address mapping");
    TEST_ASSERT(expected_size == (regmap.aturela[ATU_DYN_SLOT_START] - regmap.atursla[ATU_DYN_SLOT_START] + 1U),
        "Wrong registers to store region size");
}

static void test_natdrv_atu_map_addr_size_zero_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;
    uint32_t bit_mask;

    set_default_register_values();

    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.dynamically_allocate_logical_address = true;
    addr_req.size = 0x0;
    bit_mask = ((0x1 << ATU_DYN_SLOT_COUNT) -1 ) << ATU_DYN_SLOT_START;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Successful atu driver initialization");

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_MEM_INVALID_ARG, "Expected error while mapping as a result of wrong size");
    TEST_ASSERT((regmap.atuc & bit_mask) == ATU_C_RESET_VALUE, "ATUC register wrong value");
}

static void test_natdrv_atu_static_size_zero_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_size_zero[] =
    {
            /* Dummy slot 0*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
                .size = 0,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
            /* Dummy slot 1*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 1 * ATU_DUMMY_OFFSET,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 1 * ATU_DUMMY_OFFSET,
                .size = 0,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_size_zero, 1);
    TEST_ASSERT(err == ATU_ERR_MEM_INVALID_ARG, "Expected error as a result of zero size");

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_size_zero, 2);
    TEST_ASSERT(err == ATU_ERR_MEM_INVALID_ARG, "Expected error as a result of zero size");
}

static void test_natdrv_atu_static_unsorted_log_addr_ok( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_unsorted_log_addr[] =
    {
            /* Dummy slot 0*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 2 * ATU_DUMMY_OFFSET,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 2 * ATU_DUMMY_OFFSET,
                .size = ATU_DUMMY_OFFSET,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
            /* Dummy slot 1*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 1 * ATU_DUMMY_OFFSET,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 1 * ATU_DUMMY_OFFSET,
                .size = ATU_DUMMY_OFFSET,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
            /* Dummy slot 2*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
                .size = ATU_DUMMY_OFFSET,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_unsorted_log_addr, 3);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");
}

static void test_natdrv_atu_static_phys_addr_alignment_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_unaligned_phys_addr[] =
    {
            /* Dummy slot 0*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 0x1,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
                .size = 3 * ATU_DUMMY_SLOT_SIZE,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_unaligned_phys_addr, 1);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected atu alignment error");
}

static void test_natdrv_atu_static_log_addr_alignment_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_unaligned_log_addr[] =
    {
            /* Dummy slot 0*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 0x1,
                .size = 3 * ATU_DUMMY_SLOT_SIZE,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_unaligned_log_addr, 1);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected atu alignment error");
}

static void test_natdrv_atu_static_size_alignment_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    const struct atu_region_map_t atu_regions_static_unaligned_size[] =
    {
            /* Dummy slot 0*/
            {
                .phys_addr = ATU_DUMMY_SLOT_PHY_ADDR,
                .log_addr = ATU_DUMMY_SLOT_LOG_ADDR,
                .size = 3 * ATU_DUMMY_SLOT_SIZE + 0x1,
                .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS,
            },
    };

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, atu_regions_static_unaligned_size, 1);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected atu alignment error");
}

static void test_natdrv_atu_dyn_phys_addr_alignment_fail( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;
    uint32_t bit_mask;

    set_default_register_values();

    bit_mask = ((0x1 << ATU_DYN_SLOT_COUNT) -1 ) << ATU_DYN_SLOT_START;

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 0x1;
    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.dynamically_allocate_logical_address = true;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT((regmap.atuc & bit_mask) == ATU_C_RESET_VALUE, "ATUC register wrong value");
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected atu alignment error");
}

static void test_natdrv_atu_dyn_size_alignment_ok( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;
    uint64_t expected_size;
    uint8_t ps;

    set_default_register_values();

    ps = ATU_GET_ATUPS(&regmap);

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DUMMY_SLOT_SIZE + 0x1;
    addr_req.dynamically_allocate_logical_address = true;
    expected_size = addr_req.size >> ps;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
}

static void test_natdrv_atu_dyn_use_existing_region( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DUMMY_SLOT_SIZE * 2;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.dynamically_allocate_logical_address = false;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");

    /* Request same region with smaller size */
    addr_req.size = ATU_DUMMY_SLOT_SIZE;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
}

static void test_natdrv_atu_dyn_map_and_free_all( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.dynamically_allocate_logical_address = false;

    for (int i = 0; i < ATU_DYN_SLOT_COUNT; i++) {
        addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR + i * ATU_DUMMY_SLOT_SIZE;
        addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + i * ATU_DUMMY_SLOT_SIZE;

        err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
        TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
    }

    /* Try another mapping a too high slot */
    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR + ATU_DYN_SLOT_COUNT * ATU_DUMMY_SLOT_SIZE;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + ATU_DYN_SLOT_COUNT * ATU_DUMMY_SLOT_SIZE;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_SLOT_NOT_AVAIL, "No more available slots");

    /* Free all slots */
    for (int i = 0; i < ATU_DYN_SLOT_COUNT; i++) {
        addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR + i * ATU_DUMMY_SLOT_SIZE;

        err = atu_free_addr(&ATU_DEV_S_TEST, addr_req.log_addr);
        TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu freeing");
    }
}

static void test_natdrv_atu_dyn_map_same_region_overflow_size( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.dynamically_allocate_logical_address = false;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");

    /* Request same region with bigger size */
    addr_req.size = ATU_DUMMY_SLOT_SIZE * 2;
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_MAPPING_TOO_SMALL, "The found region should be too small");
    TEST_ASSERT(addr_req.size == ATU_DUMMY_SLOT_SIZE, "Should equal the available space");
}

static void test_natdrv_atu_dyn_use_existing_region_different_phys( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);

    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = 3 * ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.dynamically_allocate_logical_address = false;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");

    addr_req.log_addr += ATU_DUMMY_SLOT_SIZE;
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Same region with different add value is erronous");

    /*
     * The requests start inside of an existing logical region that should be reused, but the
     * physical region is different
     */
    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR + ATU_DUMMY_SLOT_SIZE;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + 3 * ATU_DUMMY_SLOT_SIZE;
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_MAPPING_INVALID, "Region with overlapping logical space is erronous");

    /* Now allocate the same region with a total different logical address */
    addr_req.log_addr = ATU_DUMMY_SLOT_LOG_ADDR + 3 * ATU_DUMMY_SLOT_SIZE;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Can not access physical region from multiple logical ones");
}

static void test_natdrv_atu_dyn_memory_bank_testing( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);

    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.dynamically_allocate_logical_address = true;

    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
    TEST_ASSERT((ATU_DYN_SEC_LOG_ADDR_START <= addr_req.log_addr) &&
        (addr_req.log_addr < ATU_DYN_SEC_LOG_ADDR_START + ATU_DYN_SEC_LOG_ADDR_SIZE),
        "The logical address should be in the secure bank");

    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR + ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_NONSEC_OUT_ATTR;
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
    TEST_ASSERT((ATU_DYN_NON_SEC_LOG_ADDR_START <= addr_req.log_addr) &&
        (addr_req.log_addr < ATU_DYN_NON_SEC_LOG_ADDR_START + ATU_DYN_NON_SEC_LOG_ADDR_SIZE),
        "The logical address should be in the nonsecure bank");
}

static void test_natdrv_atu_dyn_slot_user_counting( struct test_result_t *ret )
{
    enum atu_error_t err;
    struct atu_region_map_t addr_req;

    set_default_register_values();

    err = atu_drv_init(&ATU_DEV_S_TEST, test_atu_regions_static, test_atu_stat_count);

    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu driver initialization");

    addr_req.size = ATU_DUMMY_SLOT_SIZE;
    addr_req.out_bus_attr = ATU_SEC_OUT_ATTR;
    addr_req.phys_addr = ATU_DUMMY_SLOT_PHY_ADDR;

    for (int i = 0; i < UINT8_MAX; i++) {
        err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
        TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
    }

    /* Try another mapping a too high slot */
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_MAPPING_NOT_AVAIL, "Too many users");

    /* Free a single user */
    err = atu_free_addr(&ATU_DEV_S_TEST, addr_req.log_addr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu freeing");

    /* Now a new user can use it */
    err = atu_map_addr(&ATU_DEV_S_TEST, &addr_req);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful atu address mapping");
}

static struct conditional_test_t tests[] =
{
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_null_dev,
            "ATU_RSE_LIB_TEST_0001",
            "atu_drv_init null device test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_config_errors,
            "ATU_RSE_LIB_TEST_0002",
            "atu_drv_init too many static slots"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_static_count_overflow,
            "ATU_RSE_LIB_TEST_0003",
            "atu_drv_init slot count arg overflow"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_config_errors,
            "ATU_RSE_LIB_TEST_0004",
            "atu_drv_init too many dynamic slots"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_ok,
            "ATU_RSE_LIB_TEST_0005",
            "atu_drv_init success test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_deinit_null_dev,
            "ATU_RSE_LIB_TEST_0006",
            "atu_drv_deinit null device test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_deinit_static_count_overflow,
            "ATU_RSE_LIB_TEST_0007",
            "atu_drv_deinit slot count arg overflow"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_deinit_ok,
            "ATU_RSE_LIB_TEST_0008",
            "atu_drv_deinit success test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_drv_init_addr_overlap_fail,
            "ATU_RSE_LIB_TEST_0009",
            "atu_drv_init address overlapping test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_map_addr_null_fail,
            "ATU_RSE_LIB_TEST_0010",
            "atu_map_addr null device test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_map_addr_size_higher_than_range_fail,
            "ATU_RSE_LIB_TEST_0011",
            "atu_map_addr size overflow test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_map_addr_size_lower_than_page_size_ok,
            "ATU_RSE_LIB_TEST_0012",
            "atu_map_addr size alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_map_addr_size_zero_fail,
            "ATU_RSE_LIB_TEST_0013",
            "atu_map_addr zero size test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_static_size_zero_fail,
            "ATU_RSE_LIB_TEST_0014",
            "atu_drv_init static configuration size error test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_static_unsorted_log_addr_ok,
            "ATU_RSE_LIB_TEST_0015",
            "atu_drv_init unsorted static config test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_static_phys_addr_alignment_fail,
            "ATU_RSE_LIB_TEST_0016",
            "atu_drv_init static config physical address alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_static_log_addr_alignment_fail,
            "ATU_RSE_LIB_TEST_0017",
            "atu_drv_init static config logical address alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_static_size_alignment_fail,
            "ATU_RSE_LIB_TEST_0018",
            "atu_drv_init static config size alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_phys_addr_alignment_fail,
            "ATU_RSE_LIB_TEST_0019",
            "atu_map_addr dynamic config physical address alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_size_alignment_ok,
            "ATU_RSE_LIB_TEST_0020",
            "atu_map_addr dynamic config size alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_use_existing_region,
            "ATU_RSE_LIB_TEST_0021",
            "atu_map_addr dynamic config size alignment test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_map_and_free_all,
            "ATU_RSE_LIB_TEST_0022",
            "Fill all slots and free them"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_map_same_region_overflow_size,
            "ATU_RSE_LIB_TEST_0023",
            "Request existing region, but too huge size"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_use_existing_region_different_phys,
            "ATU_RSE_LIB_TEST_0024",
            "Requesting existing region with different add value"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_memory_bank_testing,
            "ATU_RSE_LIB_TEST_0025",
            "Test mapping regions in both banks"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_dyn_slot_user_counting,
            "ATU_RSE_LIB_TEST_0026",
            "Test the user counter of the slots"
        },
    },
};

void add_natdrv_atu_rse_lib_tests(struct test_suite_t *p_ts, uint32_t ts_size) {
    add_conditional_tests_to_testsuite(tests, ARRAY_SIZE(tests), p_ts, ts_size);
}
