/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_ATTEST_H__
#define __CONFIG_PARTITION_ATTEST_H__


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
#if (!defined(ATTEST_TOKEN_PROFILE_PSA_IOT_1)) && \
    (!defined(ATTEST_TOKEN_PROFILE_PSA_2_0_0)) && \
    (!defined(ATTEST_TOKEN_PROFILE_ARM_CCA))
#define ATTEST_TOKEN_PROFILE_PSA_IOT_1
#endif


#endif /* __CONFIG_PARTITION_ATTEST_H__ */
