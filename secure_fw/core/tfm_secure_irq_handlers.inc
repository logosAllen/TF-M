/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

extern void priv_irq_handler_main(uint32_t partition_id,
                                  uint32_t unpriv_handler);

/* Forward declarations of unpriv IRQ handlers*/
#ifdef TFM_PARTITION_TEST_CORE
extern void SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ_isr(void);
#endif /* TFM_PARTITION_TEST_CORE */


/* Definitions of privileged IRQ handlers */
#ifdef TFM_PARTITION_TEST_CORE
void TIMER0_Handler(void)
{
    priv_irq_handler_main(0x0000010B, (uint32_t)SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ_isr);
}

#endif /* TFM_PARTITION_TEST_CORE */

