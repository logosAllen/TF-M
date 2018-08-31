/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdio.h>

#include "test/framework/test_framework_helpers.h"
#include "tfm_crypto_veneers.h"

/* List of tests */
static void tfm_crypto_test_5001(struct test_result_t *ret);

static struct test_t crypto_tests[] = {
    {&tfm_crypto_test_5001, "TFM_CRYPTO_TEST_5001",
     "Test PSA allocation operation interface from secure", {0}},
};

void register_testsuite_s_crypto_interface(struct test_suite_t *p_test_suite)
{
    uint32_t list_size = (sizeof(crypto_tests) / sizeof(crypto_tests[0]));

    set_testsuite("Crypto secure interface tests (TFM_CRYPTO_TEST_5XXX)",
                  crypto_tests, list_size, p_test_suite);
}

/**
 * \brief Secure interface test for Crypto
 *
 */
static void tfm_crypto_test_5001(struct test_result_t *ret)
{
    psa_cipher_operation_t *oper = NULL;
    psa_status_t status = PSA_SUCCESS;

    /* Request operation allocation */
    status = tfm_crypto_veneer_alloc_operation(
                                   TFM_CRYPTO_CIPHER_OPERATION, (void **)&oper);
    if(status != PSA_SUCCESS) {
        TEST_FAIL("PSA operation allocation should not fail");
        return;
    }

    /* Check the allocated operation */
    status = tfm_crypto_veneer_check_operation(
                                     TFM_CRYPTO_CIPHER_OPERATION, (void *)oper);
    if(status != PSA_SUCCESS) {
        TEST_FAIL("PSA operation validation should not fail");
        return;
    }

    /* Release the allocated operation */
    status = tfm_crypto_veneer_release_operation((void *)oper);
    if(status != PSA_SUCCESS) {
        TEST_FAIL("PSA operation release should not fail");
        return;
    }

    ret->val = TEST_PASSED;
}
