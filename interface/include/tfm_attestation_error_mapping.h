/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ATTESTATION_ERROR_MAPPING_H__
#define __ATTESTATION_ERROR_MAPPING_H__

#include "tfm_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The return value is shared with the TFM partition status value. The ATTEST
 * return codes shouldn't overlap with predefined TFM status values.
 */
#define PSA_ATTEST_ERR_OFFSET (TFM_PARTITION_SPECIFIC_ERROR_MIN)

/*
#define PSA_ATTEST_ERR_SUCCESS \
      ( PSA_ATTEST_ERR_SUCCESS                 + PSA_ATTEST_ERR_OFFSET)
*/
#define PSA_ATTEST_ERR_INIT_FAILED \
      ( PSA_ATTEST_ERR_INIT_FAILED             + PSA_ATTEST_ERR_OFFSET)

#define PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW \
      ( PSA_ATTEST_ERR_TOKEN_BUFFER_OVERFLOW   + PSA_ATTEST_ERR_OFFSET)

#define PSA_ATTEST_ERR_CLAIM_UNAVAILABLE \
      ( PSA_ATTEST_ERR_CLAIM_UNAVAILABLE       + PSA_ATTEST_ERR_OFFSET)

#define PSA_ATTEST_ERR_INVALID_INPUT \
      ( PSA_ATTEST_ERR_INVALID_INPUT           + PSA_ATTEST_ERR_OFFSET)

#define PSA_ATTEST_ERR_GENERAL \
      ( PSA_ATTEST_ERR_GENERAL                 + PSA_ATTEST_ERR_OFFSET)

#ifdef __cplusplus
}
#endif

#endif /* __ATTESTATION_ERROR_MAPPING_H__ */
