/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_ATTEST_H__
#define __CONFIG_PARTITION_ATTEST_H__

#include "config_tfm.h"

/* Include optional claims in initial attestation token */
#ifndef ATTEST_INCLUDE_OPTIONAL_CLAIMS
#define ATTEST_INCLUDE_OPTIONAL_CLAIMS 1
#endif

/* Include COSE key-id in initial attestation token */
#ifndef ATTEST_INCLUDE_COSE_KEY_ID
#define ATTEST_INCLUDE_COSE_KEY_ID     0
#endif

/* The stack size of the Initial Attestation Secure Partition */
#ifndef ATTEST_STACK_SIZE
#define ATTEST_STACK_SIZE              0x700
#endif

/* Set the initial attestation token profile */
#if (ATTEST_TOKEN_PROFILE_PSA_IOT_1 != 1) && \
    (ATTEST_TOKEN_PROFILE_PSA_2_0_0 != 1) && \
    (ATTEST_TOKEN_PROFILE_ARM_CCA != 1)
#define ATTEST_TOKEN_PROFILE_PSA_IOT_1 1
#endif

#endif /* __CONFIG_PARTITION_ATTEST_H__ */
