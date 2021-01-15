/*
 * Copyright (c) 2021, Nordic Semiconductor ASA. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "tfm_arch.h"
#include "tfm_fatal_error.h"
#include "tfm_spm_log.h"


uint32_t EXC_RETURN;
uint32_t MSP;
uint32_t PSP;
uint32_t *EXC_FRAME;

#ifdef FAULT_STATUS_PRESENT
uint32_t CFSR;
uint32_t HFSR;
uint32_t BFAR;
uint32_t BFARVALID;
uint32_t MMFAR;
uint32_t MMARVALID;
#ifdef TRUSTZONE_PRESENT
uint32_t SFSR;
uint32_t SFAR;
uint32_t SFARVALID;
#endif
#endif


void store_context(uint32_t LR_in, uint32_t MSP_in, uint32_t PSP_in)
{
    EXC_RETURN = LR_in;
    MSP = MSP_in;
    PSP = PSP_in;
    EXC_FRAME = get_exception_frame(EXC_RETURN, MSP, PSP);

#ifdef FAULT_STATUS_PRESENT
    CFSR = SCB->CFSR;
    HFSR = SCB->HFSR;
    BFAR = SCB->BFAR;
    BFARVALID = CFSR & SCB_CFSR_BFARVALID_Msk;
    MMFAR = SCB->MMFAR;
    MMARVALID = CFSR & SCB_CFSR_MMARVALID_Msk;
#ifdef TRUSTZONE_PRESENT
    SFSR = SAU->SFSR;
    SFAR = SAU->SFAR;
    SFARVALID = SFSR & SAU_SFSR_SFARVALID_Msk;
#endif
#endif
}

void print_error_context(void)
{
    SPMLOG_DBGMSG("Here is some context for the exception:\n");
    SPMLOG_DBGMSGVAL("    EXC_RETURN (LR): ", EXC_RETURN);
    SPMLOG_DBGMSG("    Exception came from");
#ifdef TRUSTZONE_PRESENT
    if (is_return_secure_stack(EXC_RETURN)) {
        SPMLOG_DBGMSG(" secure FW in");
    } else {
        SPMLOG_DBGMSG(" non-secure FW in");
    }
#endif
    if (is_return_thread_mode(EXC_RETURN)) {
        SPMLOG_DBGMSG(" thread mode.\n");
    } else {
        SPMLOG_DBGMSG(" handler mode.\n");
    }
    SPMLOG_DBGMSGVAL("    MSP(_S):  ", MSP);
    SPMLOG_DBGMSGVAL("    PSP(_S):  ", PSP);
    SPMLOG_DBGMSGVAL("    Exception frame at: ", (uint32_t)EXC_FRAME);
    SPMLOG_DBGMSGVAL("        R0:  ", EXC_FRAME[0]);
    SPMLOG_DBGMSGVAL("        R1:  ", EXC_FRAME[1]);
    SPMLOG_DBGMSGVAL("        R2:  ", EXC_FRAME[2]);
    SPMLOG_DBGMSGVAL("        R3:  ", EXC_FRAME[3]);
    SPMLOG_DBGMSGVAL("        R12: ", EXC_FRAME[4]);
    SPMLOG_DBGMSGVAL("        LR:  ", EXC_FRAME[5]);
    SPMLOG_DBGMSGVAL("        PC:  ", EXC_FRAME[6]);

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
#ifdef TRUSTZONE_PRESENT
    SPMLOG_DBGMSGVAL("    SFSR: ", SFSR);
    if (SFARVALID) {
        SPMLOG_DBGMSGVAL("    SFAR: ", SFAR);
    } else {
        SPMLOG_DBGMSG("    SFAR: Not Valid\n");
    }
#endif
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
