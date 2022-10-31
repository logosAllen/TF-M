/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_PS_H__
#define __CONFIG_PARTITION_PS_H__


/* Create flash FS if it doesn't exist for Protected Storage partition */
#ifndef PS_CREATE_FLASH_LAYOUT
#define PS_CREATE_FLASH_LAYOUT          1
#endif

/* Enable encryption for Protected Storage partition */
#ifndef PS_ENCRYPTION
#define PS_ENCRYPTION                   1
#endif

/* Enable emulated RAM FS for platforms that don't have flash for Protected Storage partition */
#ifndef PS_RAM_FS
#define PS_RAM_FS                       0
#endif

/* Enable rollback protection for Protected Storage partition */
#ifndef PS_ROLLBACK_PROTECTION
#define PS_ROLLBACK_PROTECTION          1
#endif

/* Validate filesystem metadata every time it is read from flash */
#ifndef PS_VALIDATE_METADATA_FROM_FLASH
#define PS_VALIDATE_METADATA_FROM_FLASH 1
#endif

/* The maximum asset size to be stored in the Protected Storage area */
#ifndef PS_MAX_ASSET_SIZE
#define PS_MAX_ASSET_SIZE               2048
#endif

/* The maximum number of assets to be stored in the Protected Storage area */
#ifndef PS_NUM_ASSETS
#define PS_NUM_ASSETS                   10
#endif

/* The stack size of the Protected Storage Secure Partition */
#ifndef PS_STACK_SIZE
#define PS_STACK_SIZE                    0x700
#endif


#endif /* __CONFIG_PARTITION_PS_H__ */
