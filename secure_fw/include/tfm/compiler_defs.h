/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_COMPILER_CONFIG_H__
#define __TFM_COMPILER_CONFIG_H__

/*
 * This file defines the compilers settings for TF-M SPE sources.
 *
 * - For TF-M SPE implementation reference only.
 * - Platform sources are recommended to apply its own compiler definitions if
 *   possible.
 */

#ifdef __ARMCC_VERSION /* Arm Compiler */

#define TFM_NAKED_NOINLINE          __attribute__((naked, noinline))

#define TFM_ASM_VOLATILE            __asm volatile

#define TFM_ASM_SYNTAX_UNFIED       ".syntax unified \n"

#elif defined __GNUC__ /* GNU Compiler */

#define TFM_NAKED_NOINLINE          __attribute__((naked, noinline))

#define TFM_ASM_VOLATILE            __asm volatile

#define TFM_ASM_SYNTAX_UNFIED       ".syntax unified \n"

#elif defined __ICCARM__ /* IAR Compiler */

#define TFM_NAKED_NOINLINE          __attribute__((naked, noinline))

#define TFM_ASM_VOLATILE            __asm volatile

#define TFM_ASM_SYNTAX_UNFIED

#endif

#endif /* __TFM_COMPILER_CONFIG_H__ */
