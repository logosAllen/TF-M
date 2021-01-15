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

// /* Bit positions for entries in EXC_RETURN. */
// #define EXC_RETURN_ES_Pos 0    /* Whether interrupt comes from secure code. */
// #define EXC_RETURN_SPSEL_Pos 2 /* Whether the exception frame is on the PSP. */
// #define EXC_RETURN_MODE_Pos 3  /* Whether the interrupt comes from thread mode. */
// #define EXC_RETURN_Ftype_Pos 4 /* Whether the non-FPU exception frame was stored, as opposed to the extended FPU frame. */
// #define EXC_RETURN_S_Pos 6     /* Whether the exception frame is on a secure stack. */

void inspect_error(uint32_t LR_in, uint32_t MSP_in, uint32_t PSP_in)
{
    /* Store values in volatile variables so they can easily be inspected in a
     * debugger. */
    static volatile uint32_t EXC_RETURN;
    static volatile uint32_t MSP_S;
    static volatile uint32_t PSP_S;
    static volatile uint32_t MSP_NS;
    static volatile uint32_t PSP_NS;
    static volatile uint32_t SPSEL;
    static volatile uint32_t S_STK;
    static volatile uint32_t ES;
    static volatile uint32_t *EXC_FRAME; /* Exception frame on stack. */
    static volatile uint32_t SOURCE_PC; /* Program Counter value when the error happened. */
    static volatile uint32_t CFSR; /* Configurable Fault Status Register. */
    static volatile uint32_t BFAR; /* Bus Fault address register. */
    static volatile uint32_t BFARVALID; /* Whether BFAR contains a valid address. */
    static volatile uint32_t MMFAR; /* MemManage Fault address register. */
    static volatile uint32_t MMARVALID; /* Whether MMFAR contains a valid address */

    EXC_RETURN = LR_in;
    MSP_S = MSP_in;
    PSP_S = PSP_in;
    MSP_NS = __TZ_get_MSP_NS();
    PSP_NS = __TZ_get_PSP_NS();
    SPSEL = EXC_RETURN & EXC_RETURN_SPSEL;
    S_STK = EXC_RETURN & EXC_RETURN_S;
    ES = EXC_RETURN & EXC_RETURN_ES;
    EXC_FRAME = (uint32_t *)(SPSEL ? (S_STK ? PSP_S : PSP_NS)
                                   : (S_STK ? MSP_S : MSP_NS));
    SOURCE_PC = EXC_FRAME[6];
    CFSR = SCB->CFSR;
    BFAR = SCB->BFAR;
    BFARVALID = CFSR & SCB_CFSR_BFARVALID_Msk;
    MMFAR = SCB->MMFAR;
    MMARVALID = CFSR & SCB_CFSR_MMARVALID_Msk;

    (void)EXC_RETURN;
    (void)MSP_S;
    (void)PSP_S;
    (void)MSP_NS;
    (void)PSP_NS;
    (void)SPSEL;
    (void)S_STK;
    (void)ES;
    (void)EXC_FRAME;
    (void)SOURCE_PC;
    (void)CFSR;
    (void)BFAR;
    (void)BFARVALID;
    (void)MMFAR;
    (void)MMARVALID;
}

#define INSPECT_ERROR()                          \
    __ASM volatile(                              \
    "MOV     r0, lr                         \n"  \
    "MRS     r1, MSP                        \n"  \
    "MRS     r2, PSP                        \n"  \
    "BL      inspect_error                  \n"  \
    )

/**
 * \brief Overwrites default Secure fault handler.
 */
void SecureFault_Handler(void)
{
    ERROR_MSG("Oops... Secure fault!!! You're not going anywhere!");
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
uint32_t tfm_core_svc_handler(uint32_t *svc_args, uint32_t exc_return, uint32_t *svc_args_msp);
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
    INSPECT_ERROR();

    /* A HardFault may indicate corruption of secure state, so it is essential
     * that Non-secure code does not regain control after one is raised.
     * Returning from this exception could allow a pending NS exception to be
     * taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void MemManage_Handler(void)
{
    INSPECT_ERROR();

    /* A MemManage fault may indicate corruption of secure state, so it is
     * essential that Non-secure code does not regain control after one is
     * raised. Returning from this exception could allow a pending NS exception
     * to be taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void BusFault_Handler(void)
{
    INSPECT_ERROR();

    /* A BusFault may indicate corruption of secure state, so it is essential
     * that Non-secure code does not regain control after one is raised.
     * Returning from this exception could allow a pending NS exception to be
     * taken, so the current solution is not to return.
     */
    __ASM volatile("b    .");
}

__attribute__((naked)) void UsageFault_Handler(void)
{
    INSPECT_ERROR();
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
