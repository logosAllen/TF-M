/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSS_MEMORY_SIZES_H__
#define __RSS_MEMORY_SIZES_H__

#ifdef RSS_XIP
#define VM0_SIZE                         0x00010000 /* 64 KiB */
#define VM1_SIZE                         0x00010000 /* 64 KiB */
#else
#define VM0_SIZE                         0x00100000 /* 1 MiB */
#define VM1_SIZE                         0x00100000 /* 1 MiB */
#endif /* RSS_XIP */

#endif /* __RSS_MEMORY_SIZES_H__ */
