/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSOC_NS_TESTS_H__
#define __PSOC_NS_TESTS_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "test/framework/test_framework.h"

/**
 * \brief Register testsuite for ipc non-secure interface.
 *
 * \param[in] p_test_suite The test suite to be executed.
 */
void register_testsuite_ns_psoc_interface(struct test_suite_t *p_test_suite);

#ifdef __cplusplus
}
#endif

#endif /* __PSOC_NS_TESTS_H__ */
