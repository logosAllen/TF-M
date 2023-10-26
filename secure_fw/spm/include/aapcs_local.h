/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_AAPCS_LOCAL_H__
#define __TFM_AAPCS_LOCAL_H__

#include <stdint.h>

/*
 * AAPCS: Procedure Call Standard for the Arm Architecture(IHI0042).
 *
 * This file complies with AAPCS rules for the local project(TF-M)
 * convenience. Append a 'local' postfix here in case the toolchain
 * makes 'AAPCS' as one built-in word.
 */

/*
 * Returning values in multiple argument registers:
 *
 * If a caller in assembly code requires multiple return values from a
 * callee, returning in argument registers is more convenient. This needs
 * the callee to assemble multiple return values into one fundamental data
 * type whose size exceeds the default data width, such as returning a 64-bit
 * integer on a 32-bit system separates the 64-bit into two 32-bit values
 * and gets returned in argument register 0 and 1.
 *
 * The following is the implementation for a generic 32-bit system, where
 * defined a 'dual uint32' type and related operations for returning
 * values in two argument registers. The implementation registers' name
 * (R0 and R1) are kept in type declaration as assembly coding hints, to
 * reminder the write which value is stored in R0 or R1.
 */
union u64_in_duel_u32_t {
    struct {
        uint32_t            r0;
        uint32_t            r1;
    } u32_args;

    uint64_t                u64_val;
};

#define DU32_TYPE           union u64_in_duel_u32_t
#define DU32_RET_TYPE       uint64_t

#define DU32_SET_U0U1(du, u0, u1)                             \
                        do {                                  \
                            (du).u32_args.r0 = (uint32_t)(u0);\
                            (du).u32_args.r1 = (uint32_t)(u1);\
                        } while (0)

#define DU32_SET_U0(du, u0) (du).u32_args.r0 = (uint32_t)(u0)
#define DU32_SET_U1(du, u1) (du).u32_args.r1 = (uint32_t)(u1)

#define DU32_TO_RETVAL(du)  (du).u64_val

#define DU32_GET_U0(du)     (du).u32_args.r0
#define DU32_GET_U1(du)     (du).u32_args.r1

#endif /* __TFM_AAPCS_LOCAL_H__ */
