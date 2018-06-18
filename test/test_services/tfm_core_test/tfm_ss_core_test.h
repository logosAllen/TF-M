/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SS_CORE_TEST_H__
#define __TFM_SS_CORE_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <limits.h>
#include "tfm_api.h"

/**
 * \brief Tests whether the initialisation of the service was successful.
 *
 * \return Returns \ref CORE_TEST_ERRNO_SUCCESS on success, and
 *                 \ref CORE_TEST_ERRNO_SP_NOT_INITED on failure.
 */
int32_t spm_core_test_sfn_init_success(struct psa_invec *in_vec, size_t in_len,
                                    struct psa_outvec *out_vec, size_t out_len);

/**
 * \brief Tests what happens when a service calls itself directly.
 *
 * \param[in] depth  The current depth of the call (0 when first called).
 *
 * \return Returns \ref CORE_TEST_ERRNO_SUCCESS.
 */
int32_t spm_core_test_sfn_direct_recursion(
                                    struct psa_invec *in_vec, size_t in_len,
                                    struct psa_outvec *out_vec, size_t out_len);

/**
 * \brief Entry point for multiple test cases to be executed on the secure side.
 *
 * \param[in] in_vec[0]   The id of the testcase.
 * \param[in] in_vec[1]   Core test parameters
 *
 * \return Can return various error codes.
 */
int32_t spm_core_test_sfn(struct psa_invec *in_vec, size_t in_len,
                          struct psa_outvec *out_vec, size_t out_len);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_SS_CORE_TEST_H__ */
