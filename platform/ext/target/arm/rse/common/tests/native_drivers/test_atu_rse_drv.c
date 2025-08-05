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
#include "atu_rse_drv.h"

static void test_natdrv_atu_setter_getter_test( struct test_result_t *ret )
{
    enum atu_error_t err;
    uint64_t exp_phy_addr = ATU_DUMMY_SLOT_LOG_ADDR;
    uint64_t phy_addr = 0;
    uint32_t exp_log_addr = ATU_DUMMY_SLOT_PHY_ADDR;
    uint32_t log_addr = 0;
    uint32_t exp_bus_attr = ATU_SEC_OUT_ATTR;
    uint32_t bus_attr = 0;

    set_default_register_values();

    /* Test setter and getter of start logical address */
    set_start_logical_address(&ATU_DEV_S_TEST, 0, exp_log_addr);
    err = get_start_logical_address(&ATU_DEV_S_TEST, 0, &log_addr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    TEST_ASSERT(log_addr == exp_log_addr, "Returned address differs");

    /* Test setter and getter of end logical address */
    err = set_end_logical_address(&ATU_DEV_S_TEST, 0, exp_log_addr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    err = get_end_logical_address(&ATU_DEV_S_TEST, 0, &log_addr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    TEST_ASSERT(log_addr == exp_log_addr, "Returned address differs");

    /* Test setter and getter of physical region offset */
    set_physical_region_offset(&ATU_DEV_S_TEST, 0, exp_phy_addr);
    err = get_physical_region_offset(&ATU_DEV_S_TEST, 0, &phy_addr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    TEST_ASSERT(phy_addr == exp_phy_addr, "Returned address differs");

    /* Test setter and getter of bus attributes */
    err = set_bus_attributes(&ATU_DEV_S_TEST, 0, exp_bus_attr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    err = get_bus_attributes(&ATU_DEV_S_TEST, 0, &bus_attr);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expected success");
    TEST_ASSERT(bus_attr == exp_bus_attr, "Returned address differs");
}

static void test_natdrv_atu_check_supported_region( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    err = check_supported_region(&ATU_DEV_S_TEST, NUM_REGIONS);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Expected overflow while checking supported regions");

    err = check_supported_region(&ATU_DEV_S_TEST, 0);
    TEST_ASSERT(err == ATU_ERR_NONE, "Expecting success while checking supported regions");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_initialize_region_null_dev( struct test_result_t *ret )
{
    enum atu_error_t err = atu_initialize_region(NULL, 0, 0, 0, 0);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ARG, "Expected region initialization null device error");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_initialize_region_errors( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    /* Test region boundaries */
    err = atu_initialize_region(&ATU_DEV_S_TEST, NUM_REGIONS, 0, 0, 0);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Expected region initialization region overflow");

    /* Test logical address alignment */
    err = atu_initialize_region(&ATU_DEV_S_TEST, 0, PAGE_SIZE - 1, 0, 0);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected region initialization logical address alignment error");

    /* Test logical address alignment */
    err = atu_initialize_region(&ATU_DEV_S_TEST, 0, UINT32_MAX, 0, 0);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected region initialization logical address overflow");

    /* Test physical address alignment */
    err = atu_initialize_region(&ATU_DEV_S_TEST, 0, 0, PAGE_SIZE - 1, 0);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected region initialization physical address alignment error");

    /* Test size alignment */
    err = atu_initialize_region(&ATU_DEV_S_TEST, 0, 0, 0, PAGE_SIZE - 1);
    TEST_ASSERT(err == ATU_ERR_INIT_REGION_INVALID_ADDRESS, "Expected region initialization size alignment error");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_initialize_region_ok( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    /* Test region boundaries */
    err = atu_initialize_region(&ATU_DEV_S_TEST, 0, ATU_DUMMY_SLOT_LOG_ADDR, ATU_DUMMY_SLOT_PHY_ADDR, ATU_DUMMY_SLOT_SIZE);

    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful region initialization");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_uninitialize_region_null_dev( struct test_result_t *ret )
{
    enum atu_error_t err = atu_uninitialize_region(NULL, 0);
    TEST_ASSERT(err == ATU_ERR_UNINIT_REGION_INVALID_ARG, "Expected region uninitialization null device error");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_uninitialize_region_invalid_region( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    err = atu_uninitialize_region(&ATU_DEV_S_TEST, NUM_REGIONS);
    TEST_ASSERT(err == ATU_ERR_INVALID_REGION, "Expected region uninitialization region overflow");

    ret->val = TEST_PASSED;
}

static void test_natdrv_atu_uninitialize_region_ok( struct test_result_t *ret )
{
    enum atu_error_t err;

    set_default_register_values();

    /* Test region boundaries */
    err = atu_uninitialize_region(&ATU_DEV_S_TEST, 0);

    TEST_ASSERT(err == ATU_ERR_NONE, "Expected successful region uninitialization");

    ret->val = TEST_PASSED;
}

static struct conditional_test_t tests[] =
{
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_setter_getter_test,
            "ATU_RSE_DRV_TEST_0001",
            "getter setter test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_check_supported_region,
            "ATU_RSE_DRV_TEST_0002",
            "check_supported_region test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_initialize_region_null_dev,
            "ATU_RSE_DRV_TEST_0003",
            "initialize_region null device test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_initialize_region_errors,
            "ATU_RSE_DRV_TEST_0004",
            "initialize_region argument error test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_initialize_region_ok,
            "ATU_RSE_DRV_TEST_0005",
            "initialize_region success test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_uninitialize_region_null_dev,
            "ATU_RSE_DRV_TEST_0006",
            "uninitialize_region null device test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_uninitialize_region_invalid_region,
            "ATU_RSE_DRV_TEST_0007",
            "uninitialize_region invalid region test"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_natdrv_atu_uninitialize_region_ok,
            "ATU_RSE_DRV_TEST_0008",
            "uninitialize_region success test"
        },
    },
};

void add_natdrv_atu_rse_drv_tests(struct test_suite_t *p_ts, uint32_t ts_size) {
    add_conditional_tests_to_testsuite(tests, ARRAY_SIZE(tests), p_ts, ts_size);
}
