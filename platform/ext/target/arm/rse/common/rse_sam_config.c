/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "rse_sam_config.h"

#include "device_definition.h"
#include "tfm_plat_nv_counters.h"
#include "tfm_hal_platform.h"

static uint32_t get_ecc_address(const struct sam_dev_t *dev, enum rse_sam_event_id_t event)
{
    switch (event) {
    case SAM_EVENT_SRAM_PARTIAL_WRITE:
        /* Since we only have one event for all the VMs, we have to iterate
         * through them.
         */
        for (uint32_t idx = 0; idx < 4; idx++) {
            uintptr_t addr = sam_get_vm_partial_write_addr(dev, idx);
            if (addr) {
                return addr;
            }
        }
        return 0;
    case SAM_EVENT_VM0_SINGLE_ECC_ERROR:
    case SAM_EVENT_VM1_SINGLE_ECC_ERROR:
    case SAM_EVENT_VM2_SINGLE_ECC_ERROR:
    case SAM_EVENT_VM3_SINGLE_ECC_ERROR:
        return sam_get_vm_single_corrected_err_addr(dev, event - SAM_EVENT_VM0_SINGLE_ECC_ERROR);
    case SAM_EVENT_VM0_DOUBLE_ECC_ERROR:
    case SAM_EVENT_VM1_DOUBLE_ECC_ERROR:
    case SAM_EVENT_VM2_DOUBLE_ECC_ERROR:
    case SAM_EVENT_VM3_DOUBLE_ECC_ERROR:
        return sam_get_vm_single_corrected_err_addr(dev, event - SAM_EVENT_VM0_DOUBLE_ECC_ERROR);
    case SAM_EVENT_TRAM_PARITY_ERROR:
        return sam_get_tram_single_corrected_err_addr(dev);
    default:
        return 0;
    }
}

static void increment_attack_tracking_counter_major(enum sam_event_id_t event_id)
{
    tfm_plat_increment_nv_counter(PLAT_NV_COUNTER_ATTACK_TRACKING);

    tfm_hal_system_reset();
}

#define MINOR_ATTACK_TRACKING_COUNTER 32

static void increment_attack_tracking_counter_minor(enum sam_event_id_t event_id)
{
    volatile uint32_t *tracking_counter = &((struct rse_sysctrl_t *)RSE_SYSCTRL_BASE_S)->gretexreg;

    *tracking_counter += 1;

    if (*tracking_counter >= MINOR_ATTACK_TRACKING_COUNTER) {
        increment_attack_tracking_counter_minor(event_id);
        *tracking_counter = 0;
    }
}

static void read_and_write_address(enum sam_event_id_t event_id)
{
    volatile uint64_t *vm_ptr;

#ifndef DNDEBUG
    /* In debug modes, catch this error to see if it is a programmer error */
    tfm_hal_system_halt();
#endif

    /* Handle any partial writes by reading & writing-back the affected memory
     * address.
     */
    vm_ptr = (volatile uint64_t *)get_ecc_address(&SAM_DEV_S, (enum rse_sam_event_id_t)event_id);
    if (vm_ptr) {
        *vm_ptr = *vm_ptr;
    }

    increment_attack_tracking_counter_minor(event_id);
}

static const sam_event_handler_t rse_handlers[SAM_MAX_EVENT_ID] = {
    [SAM_EVENT_TRAM_PARITY_ERROR]     = read_and_write_address,
    [SAM_EVENT_SRAM_PARTIAL_WRITE]    = read_and_write_address,
    [SAM_EVENT_VM0_SINGLE_ECC_ERROR]  = read_and_write_address,
    [SAM_EVENT_VM1_SINGLE_ECC_ERROR]  = read_and_write_address,
    [SAM_EVENT_VM2_SINGLE_ECC_ERROR]  = read_and_write_address,
    [SAM_EVENT_VM3_SINGLE_ECC_ERROR]  = read_and_write_address,

    [SAM_EVENT_CONFIG_INTEGRITY_ERROR] = increment_attack_tracking_counter_major,
    [SAM_EVENT_DUPLICATION_ERROR]     = increment_attack_tracking_counter_major,
    [SAM_EVENT_CPU_LOCKUP]            = increment_attack_tracking_counter_major,
    [SAM_EVENT_ATU_ERROR]             = increment_attack_tracking_counter_major,
    [SAM_EVENT_KMU_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_CRYPTO_PARITY_ERROR]   = increment_attack_tracking_counter_major,
    [SAM_EVENT_SIC_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_AES_DFA_ERROR]         = increment_attack_tracking_counter_major,
    [SAM_EVENT_AES_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_DMA_DCLS_ERROR]        = increment_attack_tracking_counter_major,
    [SAM_EVENT_PSI_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_BUS_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_PROCESSOR_DCLS_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_VM0_DOUBLE_ECC_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_VM1_DOUBLE_ECC_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_VM2_DOUBLE_ECC_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_VM3_DOUBLE_ECC_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_SRAM_MPC_PARITY_ERROR] = increment_attack_tracking_counter_major,
    [SAM_EVENT_SIC_MPC_PARITY_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_ATU_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_PPR_PARITY_ERROR]      = increment_attack_tracking_counter_major,
    [SAM_EVENT_SYSCTRL_PARITY_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_CPU_PPB_PARITY_ERROR]  = increment_attack_tracking_counter_major,
    [SAM_EVENT_SACFG_PARITY_ERROR]    = increment_attack_tracking_counter_major,
    [SAM_EVENT_NSACFG_PARITY_ERROR]   = increment_attack_tracking_counter_major,
    [SAM_EVENT_INTEGRITY_CHECKER_ALARM] = increment_attack_tracking_counter_major,
};

static const enum sam_response_t rse_responses[SAM_MAX_EVENT_ID] = {
    [SAM_EVENT_WATCHDOG_TIMER] = SAM_RESPONSE_COLD_RESET,

    [SAM_EVENT_CONFIG_INTEGRITY_ERROR]  = SAM_RESPONSE_CRITICAL_FAULT_INTERRUPT,
    [SAM_EVENT_DUPLICATION_ERROR]       = SAM_RESPONSE_CRITICAL_FAULT_INTERRUPT,
    [SAM_EVENT_LCM_FATAL_ERROR]         = SAM_RESPONSE_CRITICAL_FAULT_INTERRUPT,

    [SAM_EVENT_CPU_LOCKUP]              = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_ATU_ERROR]               = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_KMU_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_CRYPTO_PARITY_ERROR]     = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SIC_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_AES_DFA_ERROR]           = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_AES_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_DMA_DCLS_ERROR]          = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PSI_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_BUS_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PROCESSOR_DCLS_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PROCESSOR_RAS_SET_0]     = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PROCESSOR_RAS_SET_1]     = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PROCESSOR_RAS_SET_2]     = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SRAM_PARTIAL_WRITE]      = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM0_SINGLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM1_SINGLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM2_SINGLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM3_SINGLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM0_DOUBLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM1_DOUBLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM2_DOUBLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_VM3_DOUBLE_ECC_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SRAM_MPC_PARITY_ERROR]   = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SIC_MPC_PARITY_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_ATU_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_PPR_PARITY_ERROR]        = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SYSCTRL_PARITY_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_CPU_PPB_PARITY_ERROR]    = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_SACFG_PARITY_ERROR]      = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_NSACFG_PARITY_ERROR]     = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_INTEGRITY_CHECKER_ALARM] = SAM_RESPONSE_FAULT_INTERRUPT,
    [SAM_EVENT_TRAM_PARITY_ERROR]       = SAM_RESPONSE_FAULT_INTERRUPT,
};

void rse_enable_sam_interrupts(void)
{
    /* Enable SAM interrupts. Set SAM critical security fault to the highest
     * priority and other SAM faults to one lower priority.
     */
    NVIC_SetPriority(SAM_Critical_Sec_Fault_S_IRQn, 0);
    NVIC_SetPriority(SAM_Sec_Fault_S_IRQn, 1);
    NVIC_SetPriority(SRAM_TRAM_ECC_Err_S_IRQn, 1);
    NVIC_SetPriority(SRAM_ECC_Partial_Write_S_IRQn, 1);

    NVIC_EnableIRQ(SAM_Critical_Sec_Fault_S_IRQn);
    NVIC_EnableIRQ(SAM_Sec_Fault_S_IRQn);
    NVIC_EnableIRQ(SRAM_TRAM_ECC_Err_S_IRQn);
    NVIC_EnableIRQ(SRAM_ECC_Partial_Write_S_IRQn);
}

uint32_t rse_sam_init(bool setup_handlers_only)
{
    enum sam_error_t sam_err;

        sam_err = sam_init(&SAM_DEV_S);
        if (sam_err != SAM_ERROR_NONE) {
            return sam_err;
        }

    if (!setup_handlers_only) {
        for (uint32_t idx = 0; idx < sizeof(rse_responses) / sizeof(enum sam_response_t); idx++) {
            sam_err = sam_set_event_response(&SAM_DEV_S, idx, rse_responses[idx]);
            if (sam_err != SAM_ERROR_NONE) {
                return sam_err;
            }
        }
    }

    for (uint32_t idx = 0; idx < sizeof(rse_handlers) / sizeof(sam_event_handler_t); idx++) {
        if (rse_handlers[idx] != NULL) {
            sam_err = sam_register_event_handler(&SAM_DEV_S, idx, rse_handlers[idx]);
            if (sam_err != SAM_ERROR_NONE) {
                return sam_err;
            }
        }
    }

    /* Enable the SAM interrupts. At this point, all pending events should be
     * handled.
     */
    rse_enable_sam_interrupts();

    /* Set the SAM watchdog counter to trigger if NMI, Critical Sec Fault
     * interrupt or Sec Fault interrupt are not handled within 64K cycles.
     */
    sam_set_watchdog_counter_initial_value(&SAM_DEV_S, 0xFFFF,
                                           SAM_RESPONSE_NMI |
                                           SAM_RESPONSE_CRITICAL_FAULT_INTERRUPT |
                                           SAM_RESPONSE_FAULT_INTERRUPT);
    return 0;
}

void rse_sam_finish(void)
{
    NVIC_DisableIRQ(SAM_Critical_Sec_Fault_S_IRQn);
    NVIC_DisableIRQ(SAM_Sec_Fault_S_IRQn);
    NVIC_DisableIRQ(SRAM_TRAM_ECC_Err_S_IRQn);
    NVIC_DisableIRQ(SRAM_ECC_Partial_Write_S_IRQn);
}
