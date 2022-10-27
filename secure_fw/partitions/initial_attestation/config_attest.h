/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_PLATFORM_H__
#define __CONFIG_PARTITION_PLATFORM_H__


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

/* Include minimal development tests in the initial attestation regression test suite */
#ifndef ATTEST_INCLUDE_TEST_CODE
#define ATTEST_INCLUDE_TEST_CODE       0
#endif


#endif /* __CONFIG_PARTITION_PLATFORM_H__ */
