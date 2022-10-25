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

#ifdef TFM_CONFIG_HEADER_FILE
#include TFM_CONFIG_HEADER_FILE
#endif

/*
 * Platform defined header file for TF-M configs.
 * Path: platform/ext/target/${TFM_PLATFORM}/config_tfm_target.h
 */
#ifdef TFM_TARGET_CONFIG_HEADER_FILE
#include TFM_TARGET_CONFIG_HEADER_FILE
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

/* TF-M crypto */
#if (CRYPTO_NV_SEED == 1) && defined(CRYPTO_HW_ACCELERATOR)
#error "Invalid config: CRYPTO_NV_SEED AND CRYPTO_HW_ACCELERATOR!"
#endif

#if (CRYPTO_NV_SEED == 0) && (!defined(CRYPTO_HW_ACCELERATOR))
#error "Invalid config: NOT CRYPTO_NV_SEED AND NOT CRYPTO_HW_ACCELERATOR!"
#endif

/* Protected Storage Parttion */
#if (PS_ROLLBACK_PROTECTION == 1) && (PLATFORM_NV_COUNTER_MODULE_DISABLED == 1)
#error "Invalid config: PS_ROLLBACK_PROTECTION and PLATFORM_NV_COUNTER_MODULE_DISABLED!"
#endif

#if (PS_ROLLBACK_PROTECTION == 1) && (!defined(PS_ENCRYPTION))
#error "Invalid config: PS_ROLLBACK_PROTECTION and NOT PS_ENCRYPTION!"
#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_H__ */
