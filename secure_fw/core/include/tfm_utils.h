/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_UTILS_H__
#define __TFM_UTILS_H__

/* CPU spin here */
void tfm_core_panic(void);

/* Core assert and spin */
#ifndef NDEBUG
#define TFM_CORE_ASSERT(cond)                                       \
            do {                                                    \
                if (!(cond)) {                                      \
                    while (1)                                       \
                        ;                                           \
                }                                                   \
            } while (0)
#else
#define TFM_CORE_ASSERT(cond)
#endif

/* Get container structure start address from member */
#define TFM_GET_CONTAINER_PTR(ptr, type, member) \
    (type *)((unsigned long)(ptr) - offsetof(type, member))

/*
 * FixMe: Reserve space and call 'fn'. This code needs to
 * be refined after the booting stack usage is changed.
 */
#define SHIFT_PSP_AND_CALL(fn)   do  {        \
        __ASM volatile(                       \
            ".syntax unified           \n"    \
            "mrs    r0, psp            \n"    \
            "movs   r1, #0xff          \n"    \
            "adds   r1, #0x1           \n"    \
            "subs   r0, r1             \n"    \
            "msr    psp, r0            \n"    \
            "bl     "#fn"              \n"    \
        );                                    \
    } while (0)                               \

#endif /* __TFM_UTILS_H__ */

