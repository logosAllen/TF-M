/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "rse_test_common.h"

#include "tfm_plat_defs.h"
#include "tfm_plat_nv_counters.h"
#include "platform_nv_counters_ids.h"

/* find original defintion in nv_counter.c */
#define NV_COUNTER_SIZE sizeof(uint32_t)

struct {
    const char *name;
    enum tfm_nv_counter_t id;

    uint32_t min;
    uint32_t max;
} cntrs[] = {
    { "LFT                    ", PLAT_NV_COUNTER_LFT,                        0, 256},
    { "KRTL                   ", PLAT_NV_COUNTER_KRTL_USAGE,                 0,  64},
/*
    TODO:

    { "PS_0                   ", PLAT_NV_COUNTER_PS_0,                    0,   8},
    { "PS_1                   ", PLAT_NV_COUNTER_PS_1,                    0,   8},
    { "PS_2                   ", PLAT_NV_COUNTER_PS_2,                    0,   8},
    { "BL1_0                  ", PLAT_NV_COUNTER_BL1_0,                   0,   8},
    { "BL2_0                  ", PLAT_NV_COUNTER_BL2_0,                   0,   8},
    { "HOST_0                 ", PLAT_NV_COUNTER_HOST_0,                  0,   8},
    { "SUBPLATFORM_0          ", PLAT_NV_COUNTER_SUBPLATFORM_0,           0,   8},
    { "CM_ROTPK_REPROVISIONING", PLAT_NV_COUNTER_CM_ROTPK_REPROVISIONING, 0,   8},
    { "DM_ROTPK_REPROVISIONING", PLAT_NV_COUNTER_DM_ROTPK_REPROVISIONING, 0,   8},
    { "MAX                    ", PLAT_NV_COUNTER_MAX,                     0,   8}
*/
};
const uint32_t cntrs_size = ARRAY_SIZE(cntrs);

static void test_common_nv_counter_init( struct test_result_t *ret )
{
    enum tfm_plat_err_t err;

    err = tfm_plat_init_nv_counter();
    TEST_ASSERT(err == TFM_PLAT_ERR_SUCCESS, "Could not initialise NV COUNTERS");

    ret->val = TEST_PASSED;
}

static void test_common_nv_counter_invalid_counter(struct test_result_t *ret)
{
    enum tfm_plat_err_t err;

    uint32_t value;

    err = tfm_plat_read_nv_counter(PLAT_NV_COUNTER_MAX, sizeof(value), (uint8_t *) &value);
    TEST_ASSERT(err == TFM_PLAT_ERR_READ_NV_COUNTER_UNSUPPORTED,
            "Failed un-supported counter check");
}

static void test_common_nv_counter_read( struct test_result_t *ret )
{
    enum tfm_plat_err_t err;

    uint32_t value;

    for (uint32_t i = 0; i < cntrs_size; i++) {
        /* normal operation */
        err = tfm_plat_read_nv_counter(cntrs[i].id, sizeof(value), (uint8_t *) &value);

        if (err != TFM_PLAT_ERR_SUCCESS) {
            TEST_LOG(" > counter: %s -- Failed read\r\n", cntrs[i].name);
            TEST_ASSERT(0, "Failed in reading Counter");
        }
    }

    ret->val = TEST_PASSED;
}

static void test_common_nv_counter_increment( struct test_result_t *ret )
{
    /* FAILURE CAUSE: seems to fail the write verification */
    enum tfm_plat_err_t err;

    for (uint32_t i = 0; i < cntrs_size; i++) {
        err = tfm_plat_increment_nv_counter(cntrs[i].id);

        if (err != TFM_PLAT_ERR_SUCCESS) {
            TEST_LOG(" > counter: %s -- Failed increment\r\n", cntrs[i].name);
            TEST_ASSERT(0, "Failed in incrementing Counter");
        }
    }

    ret->val = TEST_PASSED;
}

static void test_common_nv_counter_set( struct test_result_t *ret )
{
    enum tfm_plat_err_t err;

    uint32_t value;

    for (uint32_t i = 0; i < cntrs_size; i++) {
        /* normal operation */
        err = tfm_plat_read_nv_counter(cntrs[i].id, sizeof(value), (uint8_t *) &value);

        if (err != TFM_PLAT_ERR_SUCCESS) {
            TEST_LOG(" > counter: %s -- Failed read\r\n", cntrs[i].name);
            TEST_ASSERT(0, "Failed in reading Counter");
        }

        err = tfm_plat_set_nv_counter(cntrs[i].id, value + 1);

        if (err != TFM_PLAT_ERR_SUCCESS) {
            TEST_LOG(" > counter: %s | value=%d -- Failed set\r\n",
                    cntrs[i].name, cntrs[i].max - 1);
            TEST_ASSERT(0, "Failed in setting Counter");
        }
    }

    ret->val = TEST_PASSED;
}

static struct conditional_test_t tests[] =
{
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_init,
            "NV_COUNTER_TEST_0001",
            "Check NV Counter initialisation"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_init,
            "NV_COUNTER_TEST_0001",
            "Check NV Counter initialisation"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_read,
            "NV_COUNTER_TEST_0002",
            "Check NV Counter read"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_increment,
            "NV_COUNTER_TEST_0003",
            "Check NV Counter increment"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_set,
            "NV_COUNTER_TEST_0004",
            "Check NV Counter set"
        },
    },
    {
        .any_tp_mode  = true,
        .any_sp_state = true,
        .any_lcs      = true,
        .test         = {
            &test_common_nv_counter_invalid_counter,
            "NV_COUNTER_TEST_0006",
            "Check NV Counter invalid counter check"
        },
    },
};

void add_common_nv_counter_tests(struct test_suite_t *p_ts, uint32_t ts_size) {
    add_conditional_tests_to_testsuite(tests, ARRAY_SIZE(tests), p_ts, ts_size);
}
