/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "cmsis.h"
#include "spm_ipc.h"
#include "tfm_hal_interrupt.h"
#include "tfm_peripherals_def.h"

static void *p_tfm_timer0_irq_ldinf = NULL;
static void *p_timer0_pt = NULL;

void TFM_TIMER0_IRQ_Handler(void)
{
    spm_interrupt_handler(p_timer0_pt, p_tfm_timer0_irq_ldinf);
}

enum tfm_hal_status_t tfm_timer0_irq_init(void *p_ldinf, void *p_pt)
{
    p_tfm_timer0_irq_ldinf = p_ldinf;
    p_timer0_pt = p_pt;

    NVIC_SetPriority(TFM_TIMER0_IRQ, DEFAULT_IRQ_PRIORITY);
    NVIC_ClearTargetState(TFM_TIMER0_IRQ);
    NVIC_DisableIRQ(TFM_TIMER0_IRQ);

    return TFM_HAL_SUCCESS;
}
