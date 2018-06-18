/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SS_CORE_TEST_2_H__
#define __TFM_SS_CORE_TEST_2_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <inttypes.h>
#include <limits.h>

#include "tfm_api.h"

/**
 * \brief A minimal test service to be called from another service.
 *
 * \return Returns \ref TFM_SUCCESS.
 */
int32_t spm_core_test_2_slave_service(struct psa_invec *in_vec, size_t in_len,
                                    struct psa_outvec *out_vec, size_t out_len);


/**
 * \brief Bitwise inverts the buffer received as input.
 *
 * \return Returns \ref TFM_SUCCESS on success, TFM_PARTITION_BUSY otherwise.
 */
int32_t spm_core_test_2_sfn_invert(struct psa_invec *in_vec, size_t in_len,
                                   struct psa_outvec *out_vec, size_t out_len);

/**
 * \brief A minimal test secure function to be called from another partition.
 *
 * Checks the functionality of querying the client ID of the caller service.
 *
 * \return Returns \ref TFM_SUCCESS on success, \ref CORE_TEST_ERRNO_TEST_FAULT
 *         othervise.
 */
int32_t spm_core_test_2_check_caller_client_id(void);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_SS_CORE_TEST_2_H__ */
