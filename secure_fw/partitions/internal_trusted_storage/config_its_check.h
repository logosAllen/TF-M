/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_ITS_H__
#define __CONFIG_PARTITION_ITS_H__

#include "config_tfm.h"

/* Create flash FS if it doesn't exist for Internal Trusted Storage partition */
#ifndef ITS_CREATE_FLASH_LAYOUT
#error "ITS_CREATE_FLASH_LAYOUT must be explicitly set. Default value: 1."
#endif

/* Enable emulated RAM FS for platforms that don't have flash for Internal Trusted Storage partition */
#ifndef ITS_RAM_FS
#error "ITS_RAM_FS must be explicitly set.  Default value: 0."
#endif

/* Validate filesystem metadata every time it is read from flash */
#ifndef ITS_VALIDATE_METADATA_FROM_FLASH
#error "ITS_VALIDATE_METADATA_FROM_FLASH must be explicitly set. Default value: 1."
#endif

/* The maximum asset size to be stored in the Internal Trusted Storage */
#ifndef ITS_MAX_ASSET_SIZE
#error "ITS_MAX_ASSET_SIZE must be explicitly set. Default value: 0x200."
#endif

/*
 * Size of the ITS internal data transfer buffer
 * (Default to the max asset size so that all requests can be handled in one iteration.)
 */
#ifndef ITS_BUF_SIZE
#error "ITS_BUF_SIZE must be explicitly set. Default value: ITS_MAX_ASSET_SIZE."
#endif

/* The maximum number of assets to be stored in the Internal Trusted Storage */
#ifndef ITS_NUM_ASSETS
#error "ITS_NUM_ASSETS must be explicitly set. Default value: 10."
#endif

/* The stack size of the Internal Trusted Storage Secure Partition */
#ifndef ITS_STACK_SIZE
#error "ITS_STACK_SIZE must be explicitly set. Default value: 0X720."
#endif

#endif /* __CONFIG_PARTITION_ITS_H__ */
