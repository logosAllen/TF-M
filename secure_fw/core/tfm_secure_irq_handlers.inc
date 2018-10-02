/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

#if defined(__ARM_ARCH_8M_MAIN__)
#define TFM_DEFINE_SECURE_IRQ_HANDLER(priv_handler_name,                       \
                                      unpriv_handler_name,                     \
                                      partition_id)                            \
    __attribute__((naked)) void priv_handler_name(void)                        \
    {                                                                          \
        __ASM(                                                                 \
        /* Request a depriv of the execution */                                \
        "PUSH    {r12, lr}\n"                                                  \
        "MOV     r0, #" #partition_id "\n"                                     \
        "LDR     r1, =" #unpriv_handler_name "\n"                              \
        "BL      priv_irq_handler_main\n"                                      \
        "POP     {r12, pc}\n");                                                \
    }
#elif defined(__ARM_ARCH_8M_BASE__)
#define TFM_DEFINE_SECURE_IRQ_HANDLER(priv_handler_name,                       \
                                      unpriv_handler_name,                     \
                                      partition_id)                            \
    __attribute__((naked)) void priv_handler_name(void)                        \
    {                                                                          \
        __ASM(                                                                 \
        /* Request a depriv of the execution */                                \
        "PUSH    {r7, lr}\n"                                                   \
        /* The label of the partition ID contains the part id and the */       \
        /* handler name to be unique */                                        \
        "LDR     r0, part_id" #partition_id #unpriv_handler_name "\n"          \
        "LDR     r1, =" #unpriv_handler_name "\n"                              \
        "BL      priv_irq_handler_main\n"                                      \
        "POP     {r7, pc}\n"                                                   \
        /* Align to 4 bytes boundary */                                        \
        ".align 2\n"                                                           \
        "part_id" #partition_id #unpriv_handler_name ":\n"                     \
        /* Store the partition ID in a constant pool, because it can be too */ \
        /* big to be in an immediate value */                                  \
        ".word  " #partition_id "\n");                                         \
    }
#else
#error "Unsupported ARM Architecture."
#endif

/* FIXME: The '#ifdef'/'#endif' pairs should be moved inside the condition that
 * checks whether the partition has IRQs, once the generator script supports
 * condition in a condition.
 */
/* Forward declarations of unpriv IRQ handlers*/





#ifdef TFM_PARTITION_TEST_CORE
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_CORE
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_SST
#endif /* TFM_PARTITION_TEST_SST */

#ifdef TFM_PARTITION_TEST_SECURE_SERVICES
#endif /* TFM_PARTITION_TEST_SECURE_SERVICES */



/* Definitions of privileged IRQ handlers */






#ifdef TFM_PARTITION_TEST_CORE
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_CORE
#endif /* TFM_PARTITION_TEST_CORE */

#ifdef TFM_PARTITION_TEST_SST
#endif /* TFM_PARTITION_TEST_SST */

#ifdef TFM_PARTITION_TEST_SECURE_SERVICES
#endif /* TFM_PARTITION_TEST_SECURE_SERVICES */


