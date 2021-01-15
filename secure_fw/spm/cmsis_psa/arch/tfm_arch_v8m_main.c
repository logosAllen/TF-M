/*
 * Copyright (c) 2018-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <inttypes.h>
#include "tfm_hal_device_header.h"
#include "region_defs.h"
#include "tfm_arch.h"
#include "tfm_memory_utils.h"
#include "tfm_core_utils.h"
#include "tfm_secure_api.h"
#include "spm_ipc.h"
#include "tfm/tfm_core_svc.h"
#include "tfm_spm_log.h"

#if !defined(__ARM_ARCH_8M_MAIN__) && !defined(__ARM_ARCH_8_1M_MAIN__)
#error "Unsupported ARM Architecture."
#endif

/*
 * Stack status at PendSV entry:
 *
 *                                            [ R0 - R3  ]<- PSP
 *                                            [ R12      ]
 *                                            [ LR_of_RA ]
 *                       MSP->[ ........ ]    [ RA       ]
 *                            [ ........ ]    [ XPSR     ]
 *                                            [ ........ ]
 *                                            [ ........ ]
 *
 * Stack status before calling pendsv_do_schedule():
 *
 *                       MSP->[ R4 - R11 ]
 *                            [ PSP      ]--->[ R0 - R3  ]
 *                            [ PSP Limit]    [ R12      ]
 *                            [ R2(dummy)]    [ LR_of_RA ]
 *                            [ LR       ]    [ RA       ]
 *                            [ ........ ]    [ XPSR     ]
 *                            [ ........ ]    [ ........ ]
 *                                            [ ........ ]
 *
 * tfm_pendsv_do_schedule() updates stacked context into current thread and
 * replace stacked context with context of next thread.
 *
 * Scheduler does not support handler mode thread so take PSP/PSP_LIMIT as
 * thread SP/SP_LIMIT. R2 holds dummy data due to stack operation is 8 bytes
 * aligned.
 */
#if defined(__ICCARM__)
#pragma required = tfm_pendsv_do_schedule
#endif

__attribute__((naked)) void PendSV_Handler(void)
{
    __ASM volatile(
        "mrs     r0, psp                    \n"
        "mrs     r1, psplim                 \n"
        "push    {r0, r1, r2, lr}           \n"
        "push    {r4-r11}                   \n"
        "mov     r0, sp                     \n"
        "bl      tfm_pendsv_do_schedule     \n"
        "pop     {r4-r11}                   \n"
        "pop     {r0, r1, r2, lr}           \n"
        "msr     psp, r0                    \n"
        "msr     psplim, r1                 \n"
        "bx      lr                         \n"
    );
}

void tfm_arch_init_actx(struct tfm_arch_ctx_t *p_actx,
                        uint32_t sp, uint32_t sp_limit)
{
    p_actx->sp = sp;
    p_actx->sp_limit = sp_limit;
    p_actx->lr = EXC_RETURN_THREAD_S_PSP;
}

static uint32_t EXC_RETURN; /* EXC_RETURN value in LR. */
static uint32_t MSP_S; /* Secure MSP. */
static uint32_t PSP_S; /* Secure PSP. */
static uint32_t MSP_NS; /* Non-secure MSP. */
static uint32_t PSP_NS; /* Non-secure PSP. */
static uint32_t SPSEL; /* Whether the exception frame is on the PSP. */
static uint32_t MODE; /* Whether the interrupt comes from thread mode. */
static uint32_t S_STK; /* Whether the exception frame is on a secure stack. */
static uint32_t *EXC_FRAME; /* Exception frame on stack. */
static uint32_t SOURCE_LR; /* Link Register value when the error happened. */
static uint32_t SOURCE_PC; /* Program Counter value when the error happened. */
static uint32_t CFSR; /* Configurable Fault Status Register. */
static uint32_t BFAR; /* Bus Fault address register. */
static uint32_t BFARVALID; /* Whether BFAR contains a valid address. */
static uint32_t MMFAR; /* MemManage Fault address register. */
static uint32_t MMARVALID; /* Whether MMFAR contains a valid address */

/* Store context for an exception. */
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
    CFSR = SCB->CFSR;
    BFAR = SCB->BFAR;
    BFARVALID = CFSR & SCB_CFSR_BFARVALID_Msk;
    MMFAR = SCB->MMFAR;
    MMARVALID = CFSR & SCB_CFSR_MMARVALID_Msk;
}

/* Collect and store context for an exception. Must be called first in the naked
 * exception handler.
 */
#define STORE_CONTEXT()                          \
    __ASM volatile(                              \
    "MOV     r0, lr                         \n"  \
    "MRS     r1, MSP                        \n"  \
    "MRS     r2, PSP                        \n"  \
    "BL      store_context                  \n"  \
    )

/* Print the stored exception context. */
void print_error_context(void)
{
    SPMLOG_DBGMSG("Here is some context for the exception:\n");
    SPMLOG_DBGMSGVAL("    EXC_RETURN (LR): ", EXC_RETURN);
    if (S_STK)
        SPMLOG_DBGMSG("    Exception came from secure FW");
    else
        SPMLOG_DBGMSG("    Exception came from non-secure FW");
    if (MODE)
        SPMLOG_DBGMSG(" in thread mode.\n");
    else
        SPMLOG_DBGMSG(" in handler mode.\n");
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
    SPMLOG_DBGMSGVAL("    CFSR: ", CFSR);
    if (BFARVALID)
        SPMLOG_DBGMSGVAL("    BFAR: ", BFAR);
    if (MMARVALID)
        SPMLOG_DBGMSGVAL("    MMFAR: ", MMFAR);
}

#define ERR_TYPE_SECUREFAULT 0
#define ERR_TYPE_HARDFAULT   1
#define ERR_TYPE_MEMFAULT    2
#define ERR_TYPE_BUSFAULT    3
#define ERR_TYPE_USAGEFAULT  4

void print_error(uint32_t error_type)
{
    SPMLOG_DBGMSG("FATAL ERROR: ");
    switch (error_type) {
        case ERR_TYPE_SECUREFAULT: SPMLOG_DBGMSG("SecureFault\n"); break;
        case ERR_TYPE_HARDFAULT: SPMLOG_DBGMSG("HardFault\n"); break;
        case ERR_TYPE_MEMFAULT: SPMLOG_DBGMSG("MemManage fault\n"); break;
        case ERR_TYPE_BUSFAULT: SPMLOG_DBGMSG("BusFault\n"); break;
        case ERR_TYPE_USAGEFAULT: SPMLOG_DBGMSG("UsageFault\n"); break;
        default: SPMLOG_DBGMSG("Unknown\n"); break;
    }
    print_error_context();
}

#define PRINT_ERROR(error_type) \
    __ASM volatile(                              \
    "MOV     r0, " #error_type "            \n"  \
    "BL      print_error                    \n"  \
    )

#define ERROR(error_type) \
    STORE_CONTEXT(); /* Must be called first. */ \
    PRINT_ERROR(error_type);

/**
 * \brief Overwrites default Secure fault handler.
 */
__attribute__((naked)) void SecureFault_Handler(void)
{
    ERROR(ERR_TYPE_SECUREFAULT);

    /* A SecureFault may indicate corruption of secure state, so it is essential
     * that Non-secure code does not regain control after one is raised.
     * Returning from this exception could allow a pending NS exception to be
     * taken, so the current solution is not to return.
     */
    while (1) {
        ;
    }
}

#if defined(__ICCARM__)
uint32_t tfm_core_svc_handler(uint32_t *svc_args, uint32_t exc_return);
#pragma required = tfm_core_svc_handler
#endif

__attribute__((naked)) void SVC_Handler(void)
{
    __ASM volatile(
    "MRS     r2, MSP                        \n"
    /* Check store SP in thread mode to r0 */
    "TST     lr, #4                         \n"
    "ITE     EQ                             \n"
    "MOVEQ   r0, r2                         \n"
    "MRSNE   r0, PSP                        \n"
    "MOV     r1, lr                         \n"
    "BL      tfm_core_svc_handler           \n"
    "BX      r0                             \n"
    );
}

/* Reserved for future usage */
__attribute__((naked)) void HardFault_Handler(void)
{
    ERROR(ERR_TYPE_HARDFAULT);

    /* A HardFault may indicate corruption of secure state, so it is essential
     * that Non-secure code does not regain control after one is raised.
     * Returning from this exception could allow a pending NS exception to be
     * taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void MemManage_Handler(void)
{
    ERROR(ERR_TYPE_MEMFAULT);

    /* A MemManage fault may indicate corruption of secure state, so it is
     * essential that Non-secure code does not regain control after one is
     * raised. Returning from this exception could allow a pending NS exception
     * to be taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void BusFault_Handler(void)
{
    ERROR(ERR_TYPE_BUSFAULT);

    /* A BusFault may indicate corruption of secure state, so it is essential
     * that Non-secure code does not regain control after one is raised.
     * Returning from this exception could allow a pending NS exception to be
     * taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void UsageFault_Handler(void)
{
    ERROR(ERR_TYPE_USAGEFAULT);
    __ASM volatile("b    .");
}

void tfm_arch_set_secure_exception_priorities(void)
{
    uint32_t VECTKEY;
    SCB_Type *scb = SCB;
    uint32_t AIRCR;

    /* Set PRIS flag in AIRCR */
    AIRCR = scb->AIRCR;
    VECTKEY = (~AIRCR & SCB_AIRCR_VECTKEYSTAT_Msk);
    scb->AIRCR = SCB_AIRCR_PRIS_Msk |
                 VECTKEY |
                 (AIRCR & ~SCB_AIRCR_VECTKEY_Msk);
    /* Set fault priority to less than 0x80 (with AIRCR.PRIS set) to prevent
     * Non-secure from pre-empting faults that may indicate corruption of Secure
     * state.
     */
    NVIC_SetPriority(MemoryManagement_IRQn, 0);
    NVIC_SetPriority(BusFault_IRQn, 0);
    NVIC_SetPriority(SecureFault_IRQn, 0);

    NVIC_SetPriority(SVCall_IRQn, 0);
#ifdef TFM_MULTI_CORE_TOPOLOGY
    NVIC_SetPriority(PendSV_IRQn, (1 << __NVIC_PRIO_BITS) - 1);
#else
    /*
     * Set secure PendSV priority to the lowest in SECURE state.
     *
     * IMPORTANT NOTE:
     *
     * Although the priority of the secure PendSV must be the lowest possible
     * among other interrupts in the Secure state, it must be ensured that
     * PendSV is not preempted nor masked by Non-Secure interrupts to ensure
     * the integrity of the Secure operation.
     * When AIRCR.PRIS is set, the Non-Secure execution can act on
     * FAULTMASK_NS, PRIMASK_NS or BASEPRI_NS register to boost its priority
     * number up to the value 0x80.
     * For this reason, set the priority of the PendSV interrupt to the next
     * priority level configurable on the platform, just below 0x80.
     */
    NVIC_SetPriority(PendSV_IRQn, (1 << (__NVIC_PRIO_BITS - 1)) - 1);
#endif
}

void tfm_arch_configure_coprocessors(void)
{
#if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
    /* Configure Secure access to the FPU only if the secure image is being
     * built with the FPU in use. This avoids introducing extra interrupt
     * latency when the FPU is not used by the SPE.
     */
#if defined (__FPU_USED) && (__FPU_USED == 1U)
    /* Enable Secure privileged and unprivilged access to the FP Extension */
    SCB->CPACR |= (3U << 10U*2U)     /* enable CP10 full access */
                  | (3U << 11U*2U);  /* enable CP11 full access */

    /* If the SPE will ever use the floating-point registers for sensitive data,
     * then FPCCR.TS, FPCCR.CLRONRET and FPCCR.CLRONRETS must be set at
     * initialisation and not changed again afterwards.
     */
    FPU->FPCCR |= FPU_FPCCR_TS_Msk
                  | FPU_FPCCR_CLRONRET_Msk
                  | FPU_FPCCR_CLRONRETS_Msk;
#endif

    /* Permit Non-secure access to the Floating-point Extension.
     * Note: It is still necessary to set CPACR_NS to enable the FP Extension in
     * the NSPE. This configuration is left to NS privileged software.
     */
    SCB->NSACR |= SCB_NSACR_CP10_Msk | SCB_NSACR_CP11_Msk;
#endif
}

__attribute__((naked, noinline)) void tfm_arch_clear_fp_status(void)
{
    __ASM volatile(
                   "mrs  r0, control         \n"
                   "bics r0, r0, #4          \n"
                   "msr  control, r0         \n"
                   "isb                      \n"
                   "bx   lr                  \n"
                  );
}
