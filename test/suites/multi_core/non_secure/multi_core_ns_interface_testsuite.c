/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "os_wrapper/thread.h"
#include "psa/client.h"
#include "psa/protected_storage.h"
#include "psa_manifest/sid.h"
#include "test/framework/test_framework_helpers.h"
#include "tfm_ns_mailbox.h"

/* Number of child threads for multiple outstanding PSA client call test */
#define NR_MULTI_CALL_CHILD                   NUM_MAILBOX_QUEUE_SLOT

/* The event flag to sync up between parent thread and child threads */
#define TEST_CHILD_EVENT_FLAG(x)              (uint32_t)(0x1UL << (x))

/* Max number of test rounds */
#define MAX_NR_LIGHT_TEST_ROUND               0x200
#define MAX_NR_HEAVY_TEST_ROUND               0x20

/* Default stack size for child thread */
#define MULTI_CALL_LIGHT_TEST_STACK_SIZE      0x300
#define MULTI_CALL_HEAVY_TEST_STACK_SIZE      0x800

/* Test UID copied from SST test cases */
#define TEST_UID_1                            2U
/* PS data for multiple PSA client call heavy tests */
#define PS_DATA                               "PSDataForMultiCore"
#define PS_DATA_LEN                           sizeof(PS_DATA)

/* Structure passed to test threads */
struct test_params {
    void *parent_handle;            /* The thread handle of parent thread */
    uint32_t child_idx;             /* The index of current child thread */
    uint32_t nr_rounds;             /* The number of test rounds */
    enum test_status_t ret;         /* The test result */
};

/* Multiple outstanding PSA client call test secure service SID and version */
struct multi_call_service_info {
    uint32_t sid;
    uint32_t version;
};

/*
 * If not enough secure services are defined for multiple outstanding PSA
 * client call test, the definitions below will trigger compiling error.
 */
const static struct multi_call_service_info multi_call_service_list[] = {
    {MULTI_CORE_MULTI_CLIENT_CALL_TEST_0_SID,
     MULTI_CORE_MULTI_CLIENT_CALL_TEST_0_VERSION},
    {MULTI_CORE_MULTI_CLIENT_CALL_TEST_1_SID,
     MULTI_CORE_MULTI_CLIENT_CALL_TEST_1_VERSION}
};

/* List of tests */
static void multi_client_call_light_test(struct test_result_t *ret);
static void multi_client_call_heavy_test(struct test_result_t *ret);

static struct test_t multi_core_tests[] = {
    {&multi_client_call_light_test,
     "MULTI_CLIENT_CALL_LIGHT_TEST",
     "Multiple outstanding NS PSA client calls lightweight test", {0}},
    {&multi_client_call_heavy_test,
     "MULTI_CLIENT_CALL_HEAVY_TEST",
     "Multiple outstanding NS PSA client calls heavyweight test", {0}},
};

void register_testsuite_multi_core_ns_interface(
                                              struct test_suite_t *p_test_suite)
{
    uint32_t list_size;

    list_size = (sizeof(multi_core_tests) / sizeof(multi_core_tests[0]));

    set_testsuite("TF-M test cases for multi-core topology",
                  multi_core_tests, list_size, p_test_suite);
}

static enum test_status_t multi_client_call_light_loop(uint8_t child_idx,
                                                       uint32_t nr_rounds)
{
    psa_handle_t handle;
    psa_status_t status;
    uint32_t i, nr_calls, nr_service, sid, version;
    struct psa_outvec outvec = {&nr_calls, sizeof(nr_calls)};

    nr_service = sizeof(multi_call_service_list) /
                 sizeof(multi_call_service_list[0]);
    /* Determine the secure service ID and version */
    sid = multi_call_service_list[child_idx % nr_service].sid;
    version = multi_call_service_list[child_idx % nr_service].version;

    for (i = 0; i < nr_rounds; i++) {
        handle = psa_connect(sid, version);
        if (handle <= 0) {
            TEST_LOG("Fail to connect test service!\r\n");
            return TEST_FAILED;
        }

        status = psa_call(handle, PSA_IPC_CALL, NULL, 0, &outvec, 1);
        if (status < 0) {
            TEST_LOG("Fail to call test service\r\n");
            return TEST_FAILED;
        }

        psa_close(handle);
    }

    return TEST_PASSED;
}

static void multi_client_call_light_runner(void *argument)
{
    struct test_params *params = (struct test_params *)argument;

    /* Wait for the signal to kick-off the test */
    os_wrapper_thread_wait_flag(TEST_CHILD_EVENT_FLAG(params->child_idx),
                                OS_WRAPPER_WAIT_FOREVER);

    params->ret = multi_client_call_light_loop(params->child_idx,
                                               params->nr_rounds);

    /* Notify the parent thread that the task is compelted */
    os_wrapper_thread_set_flag(params->parent_handle,
                               TEST_CHILD_EVENT_FLAG(params->child_idx));
}

/**
 * \brief Lightweight test case to verify multiple outstanding PSA client calls
 *        feature.
 */
static void multi_client_call_light_test(struct test_result_t *ret)
{
    uint8_t i, nr_child;
    void *current_thread_handle;
    uint32_t current_thread_priority, err;
    uint32_t wait_end_flags = 0;
    enum test_status_t test_ret;
    void *child_ids[NR_MULTI_CALL_CHILD];
    struct ns_mailbox_statis_res_t statis_res;
    struct test_params params[NR_MULTI_CALL_CHILD];

    tfm_ns_mailbox_tx_statis_init();

    current_thread_handle = os_wrapper_thread_get_handle();
    if (!current_thread_handle) {
        TEST_FAIL("Failed to get current thread ID\r\n");
        return;
    }

    err = os_wrapper_thread_get_priority(current_thread_handle,
                                         &current_thread_priority);
    if (err == OS_WRAPPER_ERROR) {
        TEST_FAIL("Failed to get current thread priority\r\n");
        return;
    }

    /* Create test threads one by one */
    for (i = 0; i < NR_MULTI_CALL_CHILD; i++) {
        params[i].parent_handle = current_thread_handle;
        params[i].child_idx = i;
        params[i].nr_rounds = MAX_NR_LIGHT_TEST_ROUND;

        child_ids[i] = os_wrapper_thread_new(NULL,
                                             MULTI_CALL_LIGHT_TEST_STACK_SIZE,
                                             multi_client_call_light_runner,
                                             &params[i],
                                             current_thread_priority);
        if (!child_ids[i]) {
            break;
        }
    }

    nr_child = i;
    TEST_LOG("Totally %d threads for test start\r\n", nr_child + 1);
    TEST_LOG("Each thread run 0x%x rounds tests\r\n", MAX_NR_LIGHT_TEST_ROUND);

    /*
     * Activate test threads one by one.
     * Try to make test threads to run together.
     */
    for (i = 0; i < nr_child; i++) {
        os_wrapper_thread_set_flag(child_ids[i], TEST_CHILD_EVENT_FLAG(i));
        wait_end_flags |= TEST_CHILD_EVENT_FLAG(i);
    }

    /* Use current thread to execute a test instance */
    test_ret = multi_client_call_light_loop(nr_child, MAX_NR_LIGHT_TEST_ROUND);

    /* Wait for all the test threads completes */
    os_wrapper_thread_wait_flag(wait_end_flags, OS_WRAPPER_WAIT_FOREVER);

    if (test_ret != TEST_PASSED) {
        ret->val = TEST_FAILED;
        return;
    }

    /* Check the test result of each child thread */
    for (i = 0; i < nr_child; i++) {
        if (params[i].ret != TEST_PASSED) {
            ret->val = TEST_FAILED;
            return;
        }
    }

    tfm_ns_mailbox_statis_avg_slot(&statis_res);
    TEST_LOG("Totally %d NS mailbox queue slots\r\n", NUM_MAILBOX_QUEUE_SLOT);
    TEST_LOG("%d.%d NS mailbox queue slots are occupied each time in average.\r\n",
             statis_res.avg_nr_slots, statis_res.avg_nr_slots_dime);

    ret->val = TEST_PASSED;
}

static enum test_status_t multi_client_call_heavy_test_loop(
                                                         const psa_ps_uid_t uid,
                                                         uint32_t rounds)
{
    uint32_t i;
    psa_ps_status_t status;
    char rd_data[PS_DATA_LEN];
    const psa_ps_create_flags_t flags = PSA_PS_FLAG_NONE;

    for (i = 0; i < rounds; i++) {
        status = psa_ps_set(uid, PS_DATA_LEN, PS_DATA, flags);
        if (status != PSA_PS_SUCCESS) {
            TEST_LOG("Fail to write protected object\r\n");
            return TEST_FAILED;
        }

        /* Get the entire data */
        status = psa_ps_get(uid, 0, PS_DATA_LEN, rd_data);
        if (status != PSA_PS_SUCCESS) {
            TEST_LOG("Fail to read protected object\r\n");
            return TEST_FAILED;
        }

        /* Don't care about the result */

        /* Call remove to clean up storage for the next test */
        status = psa_ps_remove(uid);
        if (status != PSA_PS_SUCCESS) {
            TEST_LOG("Fail to remove protected object\r\n");
            return TEST_FAILED;
        }
    }

    return TEST_PASSED;
}

static void multi_client_call_heavy_runner(void *argument)
{
    struct test_params *params = (struct test_params *)argument;
    const psa_ps_uid_t uid = TEST_UID_1 + params->child_idx + 1;

    /* Wait for the signal to kick-off the test */
    os_wrapper_thread_wait_flag(TEST_CHILD_EVENT_FLAG(params->child_idx),
                                OS_WRAPPER_WAIT_FOREVER);

    params->ret = multi_client_call_heavy_test_loop(uid, params->nr_rounds);

    /* Notify the parent thread that the task is compelted */
    os_wrapper_thread_set_flag(params->parent_handle,
                               TEST_CHILD_EVENT_FLAG(params->child_idx));
}

/**
 * \brief NS interface to verify multiple outstanding PSA client calls feature
 *        by calling heavyweight secure services.
 */
static void multi_client_call_heavy_test(struct test_result_t *ret)
{
    uint8_t i, nr_child;
    void *current_thread_handle;
    uint32_t current_thread_priority;
    uint32_t wait_end_flags = 0;
    uint32_t err;
    enum test_status_t test_status;
    void *child_ids[NR_MULTI_CALL_CHILD];
    struct ns_mailbox_statis_res_t statis_res;
    struct test_params params[NR_MULTI_CALL_CHILD];

    tfm_ns_mailbox_tx_statis_init();

    current_thread_handle = os_wrapper_thread_get_handle();
    if (!current_thread_handle) {
        TEST_FAIL("Failed to get current thread ID\r\n");
        return;
    }

    err = os_wrapper_thread_get_priority(current_thread_handle,
                                         &current_thread_priority);
    if (err == OS_WRAPPER_ERROR) {
        TEST_FAIL("Failed to get current thread priority\r\n");
        return;
    }

    /* Create test threads one by one */
    for (i = 0; i < NR_MULTI_CALL_CHILD; i++) {
        params[i].parent_handle = current_thread_handle;
        params[i].child_idx = i;
        params[i].nr_rounds = MAX_NR_HEAVY_TEST_ROUND;

        child_ids[i] = os_wrapper_thread_new(NULL,
                                             MULTI_CALL_HEAVY_TEST_STACK_SIZE,
                                             multi_client_call_heavy_runner,
                                             &params[i],
                                             current_thread_priority);
        if (!child_ids[i]) {
            break;
        }
    }

    nr_child = i;
    TEST_LOG("Totally %d threads for test start\r\n", nr_child + 1);
    TEST_LOG("Each thread run 0x%x rounds tests\r\n", MAX_NR_HEAVY_TEST_ROUND);

    /*
     * Activate test child threads one by one.
     * Try to make test threads to run together.
     */
    for (i = 0; i < nr_child; i++) {
        os_wrapper_thread_set_flag(child_ids[i], TEST_CHILD_EVENT_FLAG(i));
        wait_end_flags |= TEST_CHILD_EVENT_FLAG(i);
    }

    test_status = multi_client_call_heavy_test_loop(TEST_UID_1,
                                                    MAX_NR_HEAVY_TEST_ROUND);

    /* Wait for all the test threads completes */
    os_wrapper_thread_wait_flag(wait_end_flags, OS_WRAPPER_WAIT_FOREVER);

    if (test_status != TEST_PASSED) {
        ret->val = TEST_FAILED;
        return;
    }

    /* Check the test result of each child thread */
    for (i = 0; i < nr_child; i++) {
        if (params[i].ret != TEST_PASSED) {
            ret->val = TEST_FAILED;
            return;
        }
    }

    tfm_ns_mailbox_statis_avg_slot(&statis_res);
    TEST_LOG("Totally %d NS mailbox queue slots\r\n", NUM_MAILBOX_QUEUE_SLOT);
    TEST_LOG("%d.%d NS mailbox queue slots are occupied each time in average.\r\n",
             statis_res.avg_nr_slots, statis_res.avg_nr_slots_dime);

    ret->val = TEST_PASSED;
}
