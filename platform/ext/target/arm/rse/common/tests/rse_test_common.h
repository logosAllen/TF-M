/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_TEST_COMMON_H__
#define __RSE_TEST_COMMON_H__

#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>

#include "test_framework.h"
#include "device_definition.h"

#ifdef __cplusplus
extern "C" {
#endif

/* general helpers */
#define ARRAY_SIZE(_arr) (sizeof(_arr) / sizeof((_arr)[0]))

#define TEST_ASSERT(cond, msg) \
    if (!(cond)) { TEST_FAIL(msg); return; }
#define TEST_SETUP(x)    TEST_ASSERT((x) == 0, "%s", "Test setup failed")
#define TEST_TEARDOWN(x) TEST_ASSERT((x) == 0, "%s", "Test teardown failed")
#define TEST_PASSED                     \
    do {                                \
        ret->val      = TEST_PASSED;    \
        return;                         \
    } while (0)
#define TEST_SKIPPED                    \
    do {                                \
        ret->filename = __FILE__;       \
        ret->line     = __LINE__;       \
        ret->val      = TEST_SKIPPED;   \
        return;                         \
    } while (0)


struct conditional_test_t {
    bool any_lcs;
    bool any_tp_mode;
    bool any_sp_state;

    enum lcm_lcs_t lcs;
    enum lcm_tp_mode_t tp_mode;
    enum lcm_bool_t sp_enabled;

    struct test_t test;
};

void add_tests_to_testsuite(struct test_t *test_list, uint32_t test_am,
                            struct test_suite_t *p_ts, uint32_t ts_size);

void add_conditional_tests_to_testsuite(struct conditional_test_t *tests, uint32_t test_am,
                                        struct test_suite_t *p_ts, uint32_t ts_size);



/* common rse tests */
extern void add_common_nv_counter_tests(struct test_suite_t *p_ts, uint32_t ts_size);

/* native driver tests */
extern void add_natdrv_integrity_checker_tests(struct test_suite_t *p_ts, uint32_t ts_size);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_TEST_COMMON_H__ */
