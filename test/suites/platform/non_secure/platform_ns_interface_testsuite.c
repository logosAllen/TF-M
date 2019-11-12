/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "platform_ns_tests.h"
#include "tfm_platform_api.h"
#include "platform_tests_common.h"

static void tfm_platform_test_2001(struct test_result_t *ret);

static struct test_t platform_interface_tests[] = {
    {&tfm_platform_test_2001, "TFM_PLATFORM_TEST_2001",
     "Minimal platform service test", {0} },
};

void
register_testsuite_ns_platform_interface(struct test_suite_t *p_test_suite)
{
    uint32_t list_size;

    list_size = (sizeof(platform_interface_tests) /
                 sizeof(platform_interface_tests[0]));

    set_testsuite("platform Service secure interface tests"
                  "(TFM_PLATFORM_TEST_2XXX)",
                  platform_interface_tests, list_size, p_test_suite);
}

/*!
 * \brief Call the platform service with an invalid request
 */
static void tfm_platform_test_2001(struct test_result_t *ret)
{
    int32_t err;

    err = tfm_platform_ioctl((tfm_platform_ioctl_req_t) INVALID_REQUEST,
                             NULL,
                             NULL);
    if (err != TFM_PLATFORM_ERR_NOT_SUPPORTED) {
        TEST_FAIL("Call with invalid request should fail.");
        return;
    }

    ret->val = TEST_PASSED;
}
