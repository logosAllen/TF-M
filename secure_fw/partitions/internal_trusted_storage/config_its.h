/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_ITS_H__
#define __CONFIG_PARTITION_ITS_H__

#include "config_tfm.h"
#include "config_ps.h"

/* Create flash FS if it doesn't exist for Internal Trusted Storage partition */
#ifndef ITS_CREATE_FLASH_LAYOUT
#define ITS_CREATE_FLASH_LAYOUT          1
#endif

/* Enable emulated RAM FS for platforms that don't have flash for Internal Trusted Storage partition */
#ifndef ITS_RAM_FS
#define ITS_RAM_FS                       0
#endif

/* Validate filesystem metadata every time it is read from flash */
#ifndef ITS_VALIDATE_METADATA_FROM_FLASH
#define ITS_VALIDATE_METADATA_FROM_FLASH 1
#endif

/* Enable ITS_VALIDATE_METADATA_FROM_FLASH when PS_VALIDATE_METADATA_FROM_FLASH is enabled */
#if (ITS_VALIDATE_METADATA_FROM_FLASH == 0) && (PS_VALIDATE_METADATA_FROM_FLASH == 1)
#warning "ITS_VALIDATE_METADATA_FROM_FLASH is redefined to 1."
#undef ITS_VALIDATE_METADATA_FROM_FLASH
#define ITS_VALIDATE_METADATA_FROM_FLASH 1
#endif

/* The maximum asset size to be stored in the Internal Trusted Storage area */
#ifndef ITS_MAX_ASSET_SIZE
#define ITS_MAX_ASSET_SIZE               512
#endif

/*
 * When building for the PSA Crypto API tests, ensure the ITS max asset size is
 * set to at least the size of the largest asset created by the tests.
 */
#if defined(PSA_API_TEST_CRYPTO) && (ITS_MAX_ASSET_SIZE < 1229)
#warning "ITS_MAX_ASSET_SIZE is redefined to 1229."
#undef  ITS_MAX_ASSET_SIZE
#define ITS_MAX_ASSET_SIZE               1229
#endif

/*
 * Size of the ITS internal data transfer buffer
 * (Default to the max asset size so that all requests can be handled in one iteration.)
 */
#ifndef ITS_BUF_SIZE
#define ITS_BUF_SIZE                     ITS_MAX_ASSET_SIZE
#endif

/* The maximum number of assets to be stored in the Internal Trusted Storage area */
#ifndef ITS_NUM_ASSETS
#define ITS_NUM_ASSETS                   10
#endif

/* The stack size of the Internal Trusted Storage Secure Partition */
#ifndef ITS_STACK_SIZE
#define ITS_STACK_SIZE                   0x720
#endif

#endif /* __CONFIG_PARTITION_ITS_H__ */
