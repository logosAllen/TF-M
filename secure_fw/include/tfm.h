/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_H__
#define __TFM_H__

#ifdef __cplusplus
extern "C" {
#endif

#ifdef CONFIG_TFM_H
#include CONFIG_TFM_H
#endif

#ifdef CONFIG_TFM_TARGET_H
#include CONFIG_TFM_TARGET_H
#endif

#include "config_spm.h"

#ifdef TFM_PARTITION_FIRMWARE_UPDATE
#include "firmware_update/config_fwu.h"
#endif

#ifdef TFM_PARTITION_CRYPTO
#include "crypto/config_crypto.h"
#endif

#ifdef TFM_PARTITION_PROTECTED_STORAGE
#include "protected_storage/config_ps.h"
#endif

#ifdef TFM_PARTITION_INTERNAL_TRUSTED_STORAGE
#include "internal_trusted_storage/config_its.h"
#endif

#ifdef TFM_PARTITION_INITIAL_ATTESTATION
#include "initial_attestation/config_attest.h"
#endif

#ifdef TFM_PARTITION_PLATFORM
#include "platform/config_platform.h"
#endif

/* Check invalid configs. */

/* Protected Storage Parttion */
#if (PS_ROLLBACK_PROTECTION == 1) && (PLATFORM_NV_COUNTER_MODULE_DISABLED == 1)
#error "Invalid config: PS_ROLLBACK_PROTECTION and PLATFORM_NV_COUNTER_MODULE_DISABLED!"
#endif

#if (PS_ROLLBACK_PROTECTION == 1) && (PS_ENCRYPTION == 0)
#error "Invalid config: PS_ROLLBACK_PROTECTION and NOT PS_ENCRYPTION!"
#endif

/* TF-M initial attestation */
#if (ATTEST_INCLUDE_TEST_CODE == 1) && !(defined(TEST_NS_ATTESTATION) || defined (TEST_S_ATTESTATION))
#error "Invalid config: ATTEST_INCLUDE_TEST_CODE and NOT (TEST_NS_ATTESTATION or TEST_S_ATTESTATION)!"
#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_H__ */
