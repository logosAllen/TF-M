/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

/* Definitions of the signals of the IRQs */
const struct tfm_core_irq_signal_data_t tfm_core_irq_signals[] = {
#ifdef TFM_PARTITION_TEST_CORE
    { 0x0000010B, SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ, TFM_IRQ_LINE_TIMER_0, 64},
#endif /* TFM_PARTITION_TEST_CORE */
};

const size_t tfm_core_irq_signals_count = sizeof(tfm_core_irq_signals) /
                                          sizeof(*tfm_core_irq_signals);

extern void priv_irq_handler_main(uint32_t partition_id,
                                  uint32_t unpriv_handler,
                                  uint32_t irq_signal,
                                  uint32_t irq_line);

/* Forward declarations of unpriv IRQ handlers*/
#ifdef TFM_PARTITION_TEST_CORE
extern void SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ_isr(void);
#endif /* TFM_PARTITION_TEST_CORE */


/* Definitions of privileged IRQ handlers */
#ifdef TFM_PARTITION_TEST_CORE
void TIMER0_Handler(void)
{
    priv_irq_handler_main(0x0000010B, (uint32_t)SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ_isr, SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ, TFM_IRQ_LINE_TIMER_0);
}

#endif /* TFM_PARTITION_TEST_CORE */

