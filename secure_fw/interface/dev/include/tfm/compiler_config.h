/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_COMPILER_CONFIG_H__
#define __TFM_COMPILER_CONFIG_H__

/*
 * This file defines the compilers related settings for TF-M SPE sources.
 *
 * a - SPM sources must reference the definitions in this file only.
 * b - The platform sources reference the platform provided compiler settings.
 * c - Secure Partitions can reference definitions from either 'a' or 'b' but
 *     mix referencing is not allowed.
 */

#ifdef __ARMCC_VERSION

#define NAKED_NOINLINE          __attribute__((naked, noinline))

#define ASM_VOLATILE            __asm volatile

#define SYNTAX_UNFIED           ".syntax unified \n"

#elif defined __GNUC__

#define NAKED_NOINLINE          __attribute__((naked, noinline))

#define ASM_VOLATILE            __asm volatile

#define SYNTAX_UNFIED           ".syntax unified \n"

#elif defined __ICCARM__

#define NAKED_NOINLINE          __attribute__((naked, noinline))

#define ASM_VOLATILE            __asm volatile

#define SYNTAX_UNFIED

#endif

#endif /* __TFM_COMPILER_CONFIG_H__ */
