/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 * Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon
 * company) or an affiliate of Cypress Semiconductor Corporation. All rights
 * reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "internal_status_code.h"
#include "tfm_hal_device_header.h"
#include "device_definition.h"
#include "spm.h"
#include "tfm_hal_interrupt.h"
#include "tfm_peripherals_def.h"
#include "tfm_multi_core.h"
#include "interrupt.h"
#include "load/interrupt_defs.h"
#include "platform_irq.h"
#ifdef TFM_MULTI_CORE_TOPOLOGY
#include "rse_comms_hal.h"
#endif

static struct irq_t timer0_irq = {0};

void TFM_TIMER0_IRQ_Handler(void)
{
    spm_handle_interrupt(timer0_irq.p_pt, timer0_irq.p_ildi);
}

enum tfm_hal_status_t tfm_timer0_irq_init(void *p_pt,
                                          const struct irq_load_info_t *p_ildi)
{
    timer0_irq.p_ildi = p_ildi;
    timer0_irq.p_pt = p_pt;

    NVIC_SetPriority(TFM_TIMER0_IRQ, DEFAULT_IRQ_PRIORITY);
    NVIC_ClearTargetState(TFM_TIMER0_IRQ);
    NVIC_DisableIRQ(TFM_TIMER0_IRQ);

    return TFM_HAL_SUCCESS;
}

#ifdef TFM_MULTI_CORE_TOPOLOGY
enum _IRQn_Type mhu_id_to_mailbox_irq[] = {
    CMU_MHU0_Receiver_IRQn,
    CMU_MHU1_Receiver_IRQn,
    CMU_MHU2_Receiver_IRQn,
    CMU_MHU3_Receiver_IRQn,
    CMU_MHU4_Receiver_IRQn,
    CMU_MHU5_Receiver_IRQn,
    CMU_MHU6_Receiver_IRQn,
    CMU_MHU7_Receiver_IRQn,
    CMU_MHU8_Receiver_IRQn,
};

static struct irq_t mbox_irq_info[RSE_MHU_AMOUNT] = {0};

extern void *mhu_id_to_mhu_receiver_dev[];
extern void *mhu_id_to_mhu_sender_dev[];

enum tfm_hal_status_t rse_mailbox_irq_init(void *p_pt,
                                           const struct irq_load_info_t *p_ildi,
                                           uint32_t mhu_idx)
{
    /* If we can't set up the IRQ (either because this RSE doesn't use that
     * many, or because it's not mapped to a device, then disable it.
     */
    if (mhu_idx >= RSE_MHU_AMOUNT
     || mhu_id_to_mhu_sender_dev[mhu_idx] == NULL
     || mhu_id_to_mhu_receiver_dev[mhu_idx] == NULL) {
        NVIC_DisableIRQ(mhu_id_to_mailbox_irq[mhu_idx]);
        return TFM_HAL_SUCCESS;
    }

    mbox_irq_info[mhu_idx].p_pt = p_pt;
    mbox_irq_info[mhu_idx].p_ildi = p_ildi;

    /* Set MHU interrupt priority to the same as PendSV (the lowest)
     * TODO: Consider advantages/disadvantages of setting it one higher
     */
    NVIC_SetPriority(mhu_id_to_mailbox_irq[mhu_idx], NVIC_GetPriority(PendSV_IRQn));

    /* CMU_MHU<n> is a secure peripheral, so its IRQs have to target S state */
    NVIC_ClearTargetState(mhu_id_to_mailbox_irq[mhu_idx]);
    NVIC_DisableIRQ(mhu_id_to_mailbox_irq[mhu_idx]);

    if (tfm_multi_core_register_client_id_range(mhu_id_to_mhu_receiver_dev[mhu_idx],
                                                p_ildi->client_id_base,
                                                p_ildi->client_id_limit)
        != SPM_SUCCESS) {
        return TFM_HAL_ERROR_INVALID_INPUT;
    }
    return TFM_HAL_SUCCESS;
}

enum tfm_hal_status_t mailbox_irq_0_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 0);
}

enum tfm_hal_status_t mailbox_irq_1_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 1);
}

enum tfm_hal_status_t mailbox_irq_2_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 2);
}

enum tfm_hal_status_t mailbox_irq_3_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 3);
}

enum tfm_hal_status_t mailbox_irq_4_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 4);
}

enum tfm_hal_status_t mailbox_irq_5_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 5);
}

enum tfm_hal_status_t mailbox_irq_6_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 6);
}

enum tfm_hal_status_t mailbox_irq_7_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 7);
}

enum tfm_hal_status_t mailbox_irq_8_init(void *p_pt,
                                         const struct irq_load_info_t *p_ildi)
{
    return rse_mailbox_irq_init(p_pt, p_ildi, 8);
}

void rse_mailbox_irq_handler(uint32_t mhu_idx)
{
    if (mhu_idx > RSE_MHU_AMOUNT) {
        /* This should never happen */
        tfm_core_panic();
    }

    (void)tfm_multi_core_hal_receive(mhu_id_to_mhu_receiver_dev[mhu_idx],
                                     mhu_id_to_mhu_sender_dev[mhu_idx],
                                     mbox_irq_info[mhu_idx].p_ildi->source);

    /*
     * SPM will send a MAILBOX_INTERRUPT_SIGNAL to the corresponding partition
     * indicating that a message has arrived and can be processed.
     */
    spm_handle_interrupt(mbox_irq_info[mhu_idx].p_pt,
                         mbox_irq_info[mhu_idx].p_ildi);
}

void CMU_MHU0_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(0);
}

void CMU_MHU1_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(1);
}

void CMU_MHU2_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(2);
}

void CMU_MHU3_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(3);
}

void CMU_MHU4_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(4);
}

void CMU_MHU5_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(5);
}

void CMU_MHU6_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(6);
}

void CMU_MHU7_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(7);
}

void CMU_MHU8_Receiver_Handler(void)
{
    rse_mailbox_irq_handler(8);
}

#endif /* TFM_MULTI_CORE_TOPOLOGY */

static struct irq_t dma0_ch0_irq = {0};

void DMA_Combined_S_Handler(void)
{
    spm_handle_interrupt(dma0_ch0_irq.p_pt, dma0_ch0_irq.p_ildi);
}

enum tfm_hal_status_t tfm_dma0_combined_s_irq_init(void *p_pt,
                                          struct irq_load_info_t *p_ildi)
{
    dma0_ch0_irq.p_ildi = p_ildi;
    dma0_ch0_irq.p_pt = p_pt;

    NVIC_SetPriority(TFM_DMA0_COMBINED_S_IRQ, DEFAULT_IRQ_PRIORITY);
    NVIC_ClearTargetState(TFM_DMA0_COMBINED_S_IRQ);
    NVIC_DisableIRQ(TFM_DMA0_COMBINED_S_IRQ);

    return TFM_HAL_SUCCESS;
}
