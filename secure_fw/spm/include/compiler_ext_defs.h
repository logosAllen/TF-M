/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __COMPILER_EXT_DEFS_H__
#define __COMPILER_EXT_DEFS_H__

#if defined(__ARMCC_VERSION) || defined(__GNUC__) || defined(__ICCARM__)
#define __naked __attribute__((naked))
#define __section(x) __attribute__((section(x)))
#define __aligned(x) __attribute__((aligned(x)))
#endif

#endif /* __COMPILER_EXT_DEFS_H__ */
