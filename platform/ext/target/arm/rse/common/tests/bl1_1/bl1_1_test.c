/*
 * Copyright (c) 2021-22, Arm Limited. All rights reserved.
 * Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <string.h>
#include <assert.h>

#include "test_framework.h"
#include "device_definition.h"

#include "rse_provisioning_tests.h"
#include "test_state_transitions.h"

#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof((arr)[0]))

struct rse_test_t {
    bool any_tp_mode;
    enum lcm_tp_mode_t tp_mode;
    bool any_lcs;
    enum lcm_lcs_t lcs;
    bool any_sp_state;
    enum lcm_bool_t sp_enabled;
    struct test_t test;
};

static struct rse_test_t provisioning_tests[] = {
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .any_sp_state = true,
        .test = {
            &rse_bl1_provisioning_test_0001,
            "RSE_BL1_1_PROVISIONING_TEST_0001",
            "Provisioning basic bundle validation test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .any_sp_state = true,
        .test = {
            &rse_bl1_provisioning_test_0002,
            "RSE_BL1_1_PROVISIONING_TEST_0002",
            "Provisioning negative bundle validation test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .any_sp_state = true,
        .test = {
            &rse_bl1_provisioning_test_0003,
            "RSE_BL1_1_PROVISIONING_TEST_0003",
            "Provisioning invalid key test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .any_sp_state = true,
        .test = {
            &rse_bl1_provisioning_test_0004,
            "RSE_BL1_1_PROVISIONING_TEST_0004",
            "Provisioning required test"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_DM,
        .any_sp_state = true,
        .test = {
            &rse_bl1_provisioning_test_0101,
            "RSE_BL1_1_PROVISIONING_TEST_0101",
            "Provisioning key TP mode set test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_bl1_provisioning_test_0201,
            "RSE_BL1_1_PROVISIONING_TEST_0201",
            "Provisioning key setup test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_FALSE,
        .test = {
            &rse_bl1_provisioning_test_0202,
            "RSE_BL1_1_PROVISIONING_TEST_0202",
            "Provisioning key setup negative test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_FALSE,
        .test = {
            &rse_bl1_provisioning_test_0301,
            "RSE_BL1_1_PROVISIONING_TEST_0301",
            "Provisioning integration negative key setup test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_bl1_provisioning_test_0302,
            "RSE_BL1_1_PROVISIONING_TEST_0302",
            "Provisioning integration negative authentication test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_bl1_provisioning_test_0303,
            "RSE_BL1_1_PROVISIONING_TEST_0303",
            "Provisioning integration negative tag test"
        },
    },
    {
        .any_tp_mode = true,
        .any_lcs = true,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_bl1_provisioning_test_0304,
            "RSE_BL1_1_PROVISIONING_TEST_0304",
            "Provisioning integration return value test"
        },
    },
};

static struct rse_test_t state_transitions[] = {
    {
        .tp_mode = LCM_TP_MODE_VIRGIN,
        .any_lcs = true,
        .any_sp_state = true,
        .test = {
            &rse_test_virgin_to_tci_or_pci,
            "RSE_BL1_1_TRANSITIONING_TO_TCI/PCI",
            "Provisioning transition from Virgin TP mode to TCI or PCI mode"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_CM,
        .sp_enabled = LCM_FALSE,
        .test = {
            &rse_test_cm_sp_enable,
            "RSE_BL1_1_TRANSITIONING_TO_CM_SP_ENABLE",
            "Provisioning transition to CM LCS secure provisioning enable mode"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_CM,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_test_cm_to_dm,
            "RSE_BL1_1_TRANSITIONING_TO_DM",
            "Provisioning transition to DM LCS"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_DM,
        .sp_enabled = LCM_FALSE,
        .test = {
            &rse_test_dm_sp_enable,
            "RSE_BL1_1_TRANSITIONING_TO_DM_SP_ENABLE",
            "Provisioning transition to DM LCS secure provisioning enable mode"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_DM,
        .sp_enabled = LCM_TRUE,
        .test = {
            &rse_test_dm_to_se,
            "RSE_BL1_1_TRANSITIONING_TO_SE",
            "Provisioning transition to SE LCS"
        },
    },
    {
        .any_tp_mode = true,
        .lcs = LCM_LCS_SE,
        .any_sp_state = true,
        .test = {
            &rse_test_se_to_rma,
            "RSE_BL1_1_TRANSITIONING_TO_RMA",
            "Provisioning transition to RMA LCS"
        },
    },
};

static struct test_t bl1_1_extra_tests[100];


void add_test_to_testsuite(struct test_t *test_list, struct test_suite_t *p_ts,
                           uint32_t ts_size)
{
    assert(p_ts->list_size != ts_size);

    memcpy(&(p_ts->test_list[p_ts->list_size]), test_list, sizeof(struct test_t));
    p_ts->list_size += 1;
}

void add_tests_to_testsuite(struct rse_test_t *tests, uint32_t test_am,
                            struct test_suite_t *p_ts, uint32_t ts_size)
{
    enum lcm_tp_mode_t tp_mode;
    enum lcm_bool_t sp_enabled;
    enum lcm_lcs_t lcs;
    enum lcm_error_t lcm_err;
    struct rse_test_t *test;

    lcm_err = lcm_get_tp_mode(&LCM_DEV_S, &tp_mode);
    if (lcm_err != LCM_ERROR_NONE) {
        return;
    }

    lcm_err = lcm_get_sp_enabled(&LCM_DEV_S, &sp_enabled);
    if (lcm_err != LCM_ERROR_NONE) {
        return;
    }

    lcm_err = lcm_get_lcs(&LCM_DEV_S, &lcs);
    if (lcm_err != LCM_ERROR_NONE) {
        return;
    }

    for (uint32_t idx = 0; idx < test_am; idx++) {
        test = &tests[idx];

        if ((test->any_tp_mode || tp_mode == test->tp_mode)
         && (test->any_sp_state || sp_enabled == test->sp_enabled)
         && (test->any_lcs || lcs == test->lcs)) {
            add_test_to_testsuite(&(test->test), p_ts, ts_size);
        }
    }
}

void register_testsuite_extra_bl1_1(struct test_suite_t *p_test_suite)
{
    set_testsuite("RSE Tests", bl1_1_extra_tests, 0, p_test_suite);

    add_tests_to_testsuite(provisioning_tests, ARRAY_SIZE(provisioning_tests),
                           p_test_suite, ARRAY_SIZE(bl1_1_extra_tests));

    /* This one must be added last in order for the state transitions to work */
    add_tests_to_testsuite(state_transitions, ARRAY_SIZE(state_transitions),
                           p_test_suite, ARRAY_SIZE(bl1_1_extra_tests));
}
