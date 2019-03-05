/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

#ifndef __TFM_PARTITION_DEFS_INC__
#define __TFM_PARTITION_DEFS_INC__

#ifdef LAST_PARTITION_ID
#error "LAST_PARTITION_ID is defined"
#endif

#define LAST_PARTITION_ID (TFM_SP_BASE - 1)

#define TFM_SP_STORAGE_ID (0x00000100)
#if TFM_SP_STORAGE_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000100 for partition TFM_SP_STORAGE" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_STORAGE_ID

#ifdef TFM_PARTITION_AUDIT_LOG
#define TFM_SP_AUDIT_LOG_ID (0x00000101)
#if TFM_SP_AUDIT_LOG_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000101 for partition TFM_SP_AUDIT_LOG" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_AUDIT_LOG_ID
#endif /* TFM_PARTITION_AUDIT_LOG */

#define TFM_SP_CRYPTO_ID (0x00000102)
#if TFM_SP_CRYPTO_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000102 for partition TFM_SP_CRYPTO" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_CRYPTO_ID

#ifdef TFM_PARTITION_PLATFORM
#define TFM_SP_PLATFORM_ID (0x00000103)
#if TFM_SP_PLATFORM_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000103 for partition TFM_SP_PLATFORM" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_PLATFORM_ID
#endif /* TFM_PARTITION_PLATFORM */

#define TFM_SP_INITIAL_ATTESTATION_ID (0x00000104)
#if TFM_SP_INITIAL_ATTESTATION_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000104 for partition TFM_SP_INITIAL_ATTESTATION" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_INITIAL_ATTESTATION_ID

#ifdef TFM_PARTITION_TEST_CORE
#define TFM_SP_CORE_TEST_ID (0x00000105)
#if TFM_SP_CORE_TEST_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000105 for partition TFM_SP_CORE_TEST" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_CORE_TEST_ID
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_CORE
#define TFM_SP_CORE_TEST_2_ID (0x00000106)
#if TFM_SP_CORE_TEST_2_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000106 for partition TFM_SP_CORE_TEST_2" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_CORE_TEST_2_ID
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_SECURE_SERVICES
#define TFM_SP_SECURE_TEST_PARTITION_ID (0x00000108)
#if TFM_SP_SECURE_TEST_PARTITION_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000108 for partition TFM_SP_SECURE_TEST_PARTITION" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_SECURE_TEST_PARTITION_ID
#endif /* TFM_PARTITION_TEST_SECURE_SERVICES */

#ifdef TFM_PARTITION_TEST_CORE_IPC
#define TFM_SP_IPC_SERVICE_TEST_ID (0x00000109)
#if TFM_SP_IPC_SERVICE_TEST_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x00000109 for partition TFM_SP_IPC_SERVICE_TEST" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_IPC_SERVICE_TEST_ID
#endif /* TFM_PARTITION_TEST_CORE_IPC */

#ifdef TFM_PARTITION_TEST_CORE_IPC
#define TFM_SP_IPC_CLIENT_TEST_ID (0x0000010A)
#if TFM_SP_IPC_CLIENT_TEST_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x0000010A for partition TFM_SP_IPC_CLIENT_TEST" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_SP_IPC_CLIENT_TEST_ID
#endif /* TFM_PARTITION_TEST_CORE_IPC */

#ifdef TFM_PARTITION_TEST_CORE
#define TFM_IRQ_TEST_1_ID (0x0000010B)
#if TFM_IRQ_TEST_1_ID <= LAST_PARTITION_ID
#error "invalid partition ID 0x0000010B for partition TFM_IRQ_TEST_1" \
       "The id of a partition must be greater or equal to TFM_SP_BASE and the partitions" \
       "have to be in tools/tfm_manifest_list.yaml in increasing order based on their" \
       "partition id"
#endif
#undef LAST_PARTITION_ID
#define LAST_PARTITION_ID TFM_IRQ_TEST_1_ID
#endif /* TFM_PARTITION_TEST_CORE */

#define TFM_MAX_USER_PARTITIONS (11)

#endif /* __TFM_PARTITION_DEFS_INC__ */
