/*
 * Copyright (c) 2021, Nordic Semiconductor ASA. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <tfm_fatal_error.h>
#include "tfm_spm_log.h"
#include "tfm_arch.h"


#if defined(__ARM_ARCH_8_1M_MAIN__) || defined(__ARM_ARCH_8M_MAIN__) || \
    defined(__ARM_ARCH_7M__) || defined(__ARM_ARCH_7EM__)
#define FAULT_STATUS_PRESENT
#endif

uint32_t EXC_RETURN; /* EXC_RETURN value in LR. */
uint32_t MSP_S; /* Secure MSP. */
uint32_t PSP_S; /* Secure PSP. */
uint32_t MSP_NS; /* Non-secure MSP. */
uint32_t PSP_NS; /* Non-secure PSP. */
uint32_t SPSEL; /* Whether the exception frame is on the PSP. */
uint32_t MODE; /* Whether the interrupt comes from thread mode. */
uint32_t S_STK; /* Whether the exception frame is on a secure stack. */
uint32_t *EXC_FRAME; /* Exception frame on stack. */
uint32_t SOURCE_LR; /* Link Register value when the error happened. */
uint32_t SOURCE_PC; /* Program Counter value when the error happened. */

#ifdef FAULT_STATUS_PRESENT
uint32_t CFSR; /* Configurable Fault Status Register. */
uint32_t HFSR; /* Hard Fault Status Register. */
uint32_t BFAR; /* Bus Fault address register. */
uint32_t BFARVALID; /* Whether BFAR contains a valid address. */
uint32_t MMFAR; /* MemManage Fault address register. */
uint32_t MMARVALID; /* Whether MMFAR contains a valid address */
#endif


void store_context(uint32_t LR_in, uint32_t MSP_in, uint32_t PSP_in)
{
    EXC_RETURN = LR_in;
    MSP_S = MSP_in;
    PSP_S = PSP_in;
    MSP_NS = __TZ_get_MSP_NS();
    PSP_NS = __TZ_get_PSP_NS();
    SPSEL = EXC_RETURN & EXC_RETURN_SPSEL;
    MODE = EXC_RETURN & EXC_RETURN_MODE;
    S_STK = EXC_RETURN & EXC_RETURN_S;
    EXC_FRAME = (uint32_t *)(SPSEL && MODE ? (S_STK ? PSP_S : PSP_NS)
                                           : (S_STK ? MSP_S : MSP_NS));
    SOURCE_LR = EXC_FRAME[5];
    SOURCE_PC = EXC_FRAME[6];

#ifdef FAULT_STATUS_PRESENT
    CFSR = SCB->CFSR;
    HFSR = SCB->HFSR;
    BFAR = SCB->BFAR;
    BFARVALID = CFSR & SCB_CFSR_BFARVALID_Msk;
    MMFAR = SCB->MMFAR;
    MMARVALID = CFSR & SCB_CFSR_MMARVALID_Msk;
#endif
}

void print_error_context(void)
{
    SPMLOG_DBGMSG("Here is some context for the exception:\n");
    SPMLOG_DBGMSGVAL("    EXC_RETURN (LR): ", EXC_RETURN);
    if (S_STK) {
        SPMLOG_DBGMSG("    Exception came from secure FW");
    } else {
        SPMLOG_DBGMSG("    Exception came from non-secure FW");
    }
    if (MODE) {
        SPMLOG_DBGMSG(" in thread mode.\n");
    } else {
        SPMLOG_DBGMSG(" in handler mode.\n");
    }
    SPMLOG_DBGMSGVAL("    MSP_S:  ", MSP_S);
    SPMLOG_DBGMSGVAL("    PSP_S:  ", PSP_S);
    SPMLOG_DBGMSGVAL("    MSP_NS: ", MSP_NS);
    SPMLOG_DBGMSGVAL("    PSP_NS: ", PSP_NS);
    SPMLOG_DBGMSGVAL("    Exception frame at: ", (uint32_t)EXC_FRAME);
    SPMLOG_DBGMSGVAL("        R0:  ", EXC_FRAME[0]);
    SPMLOG_DBGMSGVAL("        R1:  ", EXC_FRAME[1]);
    SPMLOG_DBGMSGVAL("        R2:  ", EXC_FRAME[2]);
    SPMLOG_DBGMSGVAL("        R3:  ", EXC_FRAME[3]);
    SPMLOG_DBGMSGVAL("        R12: ", EXC_FRAME[4]);
    SPMLOG_DBGMSGVAL("        LR:  ", SOURCE_LR);
    SPMLOG_DBGMSGVAL("        PC:  ", SOURCE_PC);

#ifdef FAULT_STATUS_PRESENT
    SPMLOG_DBGMSGVAL("    CFSR: ", CFSR);
    if (BFARVALID) {
        SPMLOG_DBGMSGVAL("    BFAR: ", BFAR);
    } else {
        SPMLOG_DBGMSG("    BFAR: Not Valid\n");
    }
    if (MMARVALID) {
        SPMLOG_DBGMSGVAL("    MMFAR: ", MMFAR);
    } else {
        SPMLOG_DBGMSG("    MMFAR: Not Valid\n");
    }
    SPMLOG_DBGMSGVAL("    HFSR: ", HFSR);
#endif
}

void print_error(uint32_t error_type)
{
    SPMLOG_DBGMSG("FATAL ERROR: ");
    switch (error_type) {
    case ERR_TYPE_SECUREFAULT:
        SPMLOG_DBGMSG("SecureFault\n");
        break;
    case ERR_TYPE_HARDFAULT:
        SPMLOG_DBGMSG("HardFault\n");
        break;
    case ERR_TYPE_MEMFAULT:
        SPMLOG_DBGMSG("MemManage fault\n");
        break;
    case ERR_TYPE_BUSFAULT:
        SPMLOG_DBGMSG("BusFault\n");
        break;
    case ERR_TYPE_USAGEFAULT:
        SPMLOG_DBGMSG("UsageFault\n");
        break;
    default:
        SPMLOG_DBGMSG("Unknown\n");
        break;
    }
    print_error_context();
}
