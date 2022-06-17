/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SECURITY_DEFS_H__
#define __SECURITY_DEFS_H__

/* Generic security-related definitions */

/*
 * Stack SEAL is involved since Security Extension exists, it becomes
 * a generic security defs used by both SPM and Partitions.
 */
#define STACK_SEAL_PATTERN    0xFEF5EDA5

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

/* CMSE-specific settings */
#include <arm_cmse.h>

/* Attributes for psa api secure gateway functions */
#if defined(__GNUC__) && !defined(__ARMCC_VERSION)
/*
 * GNUARM requires noclone attribute to protect gateway function symbol from
 * being renamed and cloned
 */
#define __tz_c_veneer \
        __attribute__((cmse_nonsecure_entry, noclone, section("SFN")))
#define __tz_naked_veneer \
        __attribute__((cmse_nonsecure_entry, noclone, naked, section("SFN")))

#else /* __GNUC__ && !__ARMCC_VERSION */

#define __tz_c_veneer \
        __attribute__((cmse_nonsecure_entry, section("SFN")))
#define __tz_naked_veneer \
        __attribute__((cmse_nonsecure_entry, naked, section("SFN")))

#endif /* __GNUC__ && !__ARMCC_VERSION */

/*
 * The macro cmse_nsfptr_create defined in the gcc library uses the non-standard
 * gcc C language extension 'typeof'. TF-M is built with '-std=c99' so typeof
 * cannot be used in the code. As a workaround cmse_nsfptr_create is redefined
 * here to use only standard language elements.
 */
#undef cmse_nsfptr_create
#define cmse_nsfptr_create(p) ((uintptr_t) (p) & ~1)

#endif /* __ARM_FEATURE_CMSE */

#endif /* __SECURITY_DEFS_H__ */
