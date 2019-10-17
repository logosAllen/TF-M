/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "psa/client.h"
#ifdef TFM_PSA_API
#include "psa_manifest/sid.h"
#endif
#include "psoc_ns_tests.h"
#include "test/framework/test_framework.h"

/* List of tests */
static void tfm_psoc_test_1001(struct test_result_t *ret);

static struct test_t psoc_veneers_tests[] = {
    {&tfm_psoc_test_1001, "TFM_PSOC_TEST_1001",
     "Call PSoC level 2 isolation test service", {0}},
};

void register_testsuite_ns_psoc_interface(struct test_suite_t *p_test_suite)
{
    uint32_t list_size;

    list_size = (sizeof(psoc_veneers_tests) / sizeof(psoc_veneers_tests[0]));

    set_testsuite("PSoC non-secure level 2 isolation test (TFM_PSOC_TEST_1XXX)",
                  psoc_veneers_tests, list_size, p_test_suite);
}

/**
 * \brief Call IPC_CLIENT_TEST_PSOC_LVL2_SID RoT Service
 *  to run the PSoC level 2 isolation test.
 */
static void tfm_psoc_test_1001(struct test_result_t *ret)
{
    psa_handle_t handle;
    int test_result;
    psa_status_t status;
    struct psa_outvec outvecs[1] = {{&test_result, sizeof(test_result)}};

    handle = psa_connect(PSOC_CLIENT_TEST_LVL2_SID,
                         PSOC_CLIENT_TEST_LVL2_VERSION);
    if (handle > 0) {
        TEST_LOG("Connect success!\n");
    } else {
        TEST_LOG("The RoT Service refused the connection!\n");
        ret->val = TEST_FAILED;
        return;
    }

    status = psa_call(handle, PSA_IPC_CALL, NULL, 0, outvecs, 1);
    if (status >= 0) {
        TEST_LOG("Call success!\n");
        if (test_result > 0) {
            ret->val = TEST_PASSED;
        } else {
            TEST_LOG("%s() - test_result is %d\n", __func__, status);
            ret->val = TEST_FAILED;
        }
    } else {
        TEST_LOG("%s() - psa_call() returned %d\n", __func__, status);
        TEST_LOG("Call failed!\n");
        ret->val = TEST_FAILED;
    }

    psa_close(handle);
}
