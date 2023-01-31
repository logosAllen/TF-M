/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_PS_H__
#define __CONFIG_PARTITION_PS_H__

#include "config_tfm.h"

/* Create flash FS if it doesn't exist for Protected Storage partition */
#ifndef PS_CREATE_FLASH_LAYOUT
#error "PS_CREATE_FLASH_LAYOUT must be explicitly set. Default value: 1."
#endif

/* Enable emulated RAM FS for platforms that don't have flash for Protected Storage partition */
#ifndef PS_RAM_FS
#error "PS_RAM_FS must be explicitly set. Default value: 0."
#endif

/* Enable rollback protection for Protected Storage partition */
#ifndef PS_ROLLBACK_PROTECTION
#error "PS_ROLLBACK_PROTECTION must be explicitly set. Default value: 1."
#endif

/* Validate filesystem metadata every time it is read from flash */
#ifndef PS_VALIDATE_METADATA_FROM_FLASH
#error "PS_VALIDATE_METADATA_FROM_FLASH must be explicitly set. Default value: 1."
#endif

/* The maximum asset size to be stored in the Protected Storage */
#ifndef PS_MAX_ASSET_SIZE
#error "PS_MAX_ASSET_SIZE must be explicitly set. Default value: 0x800."
#endif

/* The maximum number of assets to be stored in the Protected Storage */
#ifndef PS_NUM_ASSETS
#error "PS_NUM_ASSETS must be explicitly set. Default value: 10."
#endif

/* The stack size of the Protected Storage Secure Partition */
#ifndef PS_STACK_SIZE
#error "PS_STACK_SIZE must be explicitly set. Default value: 0x700."
#endif

/* Check invalid configs. */
#if PS_ROLLBACK_PROTECTION && PLATFORM_NV_COUNTER_MODULE_DISABLED
#error "Invalid config: PS_ROLLBACK_PROTECTION and PLATFORM_NV_COUNTER_MODULE_DISABLED!"
#endif

#if PS_ROLLBACK_PROTECTION && (!defined(PS_ENCRYPTION))
#error "Invalid config: PS_ROLLBACK_PROTECTION and NOT PS_ENCRYPTION!"
#endif

#if (!PS_ROLLBACK_PROTECTION) && defined(PS_ENCRYPTION) && \
    (defined(PS_CRYPTO_AEAD_ALG_GCM) || defined(PS_CRYPTO_AEAD_ALG_CCM))
#error "Invalid config: NOT PS_ROLLBACK_PROTECTION and PS_ENCRYPTION and PSA_ALG_GCM or PSA_ALG_CCM!"
#endif

/* Enable ITS_VALIDATE_METADATA_FROM_FLASH when PS_VALIDATE_METADATA_FROM_FLASH is enabled */
#if PS_VALIDATE_METADATA_FROM_FLASH && (!ITS_VALIDATE_METADATA_FROM_FLASH)
#pragma message("ITS_VALIDATE_METADATA_FROM_FLASH is redefined to 1.")
#undef ITS_VALIDATE_METADATA_FROM_FLASH
#define ITS_VALIDATE_METADATA_FROM_FLASH 1
#endif

#endif /* __CONFIG_PARTITION_PS_H__ */
