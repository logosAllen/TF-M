/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

#ifndef __TFM_SERVICE_LIST_INC__
#define __TFM_SERVICE_LIST_INC__

/******** TFM_SP_STORAGE ********/
{
        "TFM_SST_SET_SID",
        TFM_SP_STORAGE_ID,
        TFM_SST_SET_SIG,
        0x00000060,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "TFM_SST_GET_SID",
        TFM_SP_STORAGE_ID,
        TFM_SST_GET_SIG,
        0x00000061,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "TFM_SST_GET_INFO_SID",
        TFM_SP_STORAGE_ID,
        TFM_SST_GET_INFO_SIG,
        0x00000062,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "TFM_SST_REMOVE_SID",
        TFM_SP_STORAGE_ID,
        TFM_SST_REMOVE_SIG,
        0x00000063,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "TFM_SST_GET_SUPPORT_SID",
        TFM_SP_STORAGE_ID,
        TFM_SST_GET_SUPPORT_SIG,
        0x00000064,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},


/******** TFM_SP_CRYPTO ********/
{
        "TFM_CRYPTO_SID",
        TFM_SP_CRYPTO_ID,
        TFM_CRYPTO_SIG,
        0x00004000,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},


/******** TFM_SP_INITIAL_ATTESTATION ********/
{
        "TFM_ATTEST_GET_TOKEN_SID",
        TFM_SP_INITIAL_ATTESTATION_ID,
        PSA_ATTEST_GET_TOKEN_SIG,
        0x00000020,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "TFM_ATTEST_GET_TOKEN_SIZE_SID",
        TFM_SP_INITIAL_ATTESTATION_ID,
        PSA_ATTEST_GET_TOKEN_SIZE_SIG,
        0x00000021,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},

#ifdef TFM_PARTITION_TEST_CORE
/******** TFM_SP_CORE_TEST ********/
{
        "SPM_CORE_TEST_INIT_SUCCESS_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_INIT_SUCCESS_SIGNAL,
        0x0000F000,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_DIRECT_RECURSION_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_DIRECT_RECURSION_SIGNAL,
        0x0000F001,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_MPU_ACCESS_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_MPU_ACCESS_SIGNAL,
        0x0000F002,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_MEMORY_PERMISSIONS_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_MEMORY_PERMISSIONS_SIGNAL,
        0x0000F003,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_SHARE_REDIRECTION_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_SHARE_REDIRECTION_SIGNAL,
        0x0000F004,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_SS_TO_SS_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_SS_TO_SS_SIGNAL,
        0x0000F005,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_SS_TO_SS_BUFFER_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_SS_TO_SS_BUFFER_SIGNAL,
        0x0000F006,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_OUTVEC_WRITE_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_OUTVEC_WRITE_SIGNAL,
        0x0000F007,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_PERIPHERAL_ACCESS_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_PERIPHERAL_ACCESS_SIGNAL,
        0x0000F008,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_GET_CALLER_CLIENT_ID_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_GET_CALLER_CLIENT_ID_SIGNAL,
        0x0000F009,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_SPM_REQUEST_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_SPM_REQUEST_SIGNAL,
        0x0000F00A,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_BLOCK_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_BLOCK_SIGNAL,
        0x0000F00B,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_NS_THREAD_SID",
        TFM_SP_CORE_TEST_ID,
        SPM_CORE_TEST_NS_THREAD_SIGNAL,
        0x0000F00C,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_CORE
/******** TFM_SP_CORE_TEST_2 ********/
{
        "SPM_CORE_TEST_2_SLAVE_SERVICE_SID",
        TFM_SP_CORE_TEST_2_ID,
        SPM_CORE_TEST_2_SLAVE_SERVICE_SIGNAL,
        0x0000F020,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_2_CHECK_CALLER_CLIENT_ID_SID",
        TFM_SP_CORE_TEST_2_ID,
        SPM_CORE_TEST_2_CHECK_CALLER_CLIENT_ID_SIGNAL,
        0x0000F021,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_2_GET_EVERY_SECOND_BYTE_SID",
        TFM_SP_CORE_TEST_2_ID,
        SPM_CORE_TEST_2_GET_EVERY_SECOND_BYTE_SIGNAL,
        0x0000F022,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
{
        "SPM_CORE_TEST_2_INVERT_SID",
        TFM_SP_CORE_TEST_2_ID,
        SPM_CORE_TEST_2_INVERT_SIGNAL,
        0x0000F023,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_SECURE_SERVICES
/******** TFM_SP_SECURE_TEST_PARTITION ********/
{
        "TFM_SECURE_CLIENT_SFN_RUN_TESTS_SID",
        TFM_SP_SECURE_TEST_PARTITION_ID,
        TFM_SECURE_CLIENT_SFN_RUN_TESTS_SIG,
        0x0000F000,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
#endif /* TFM_PARTITION_TEST_SECURE_SERVICES */

#ifdef TFM_PARTITION_TEST_CORE_IPC
/******** TFM_SP_IPC_SERVICE_TEST ********/
{
        "IPC_SID_BASIC",
        TFM_SP_IPC_SERVICE_TEST_ID,
        IPC_BASIC_SIGNAL,
        0x0000F060,
        true,
        1,
        TFM_VERSION_POLICY_STRICT
},
#endif /* TFM_PARTITION_TEST_CORE_IPC */

#ifdef TFM_PARTITION_TEST_CORE_IPC
/******** TFM_SP_IPC_CLIENT_TEST ********/
#endif /* TFM_PARTITION_TEST_CORE_IPC */

#endif /* __TFM_SERVICE_LIST_INC__ */
