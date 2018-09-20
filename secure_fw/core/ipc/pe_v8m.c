/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdio.h>

#include "pe_v8m.h"
#include "cmsis.h"
#include "psa_client.h"
#include "psa_service.h"
#include "secure_utilities.h"
#include "utils.h"
#include "thread.h"

/* This file contains the CPU code for ARM V8M */

/*
 * Thread exit zone.
 * This function is set as return address of thread entry and only
 * privileged thread could return here. Un-privileged thread triggers
 * fault if it tries to jump here and it get exited by fault handler.
 *
 * The reason of putting this function here is for fault handler checking.
 * Function address could be checked in fault handler to know it is a REAL
 * thread exit or just an exception.
 */
static void _pe_exit_zone(void)
{
    thrd_do_exit();
}

void _pe_initialize_context(struct _pe_context *ctx,
                            uint32_t r0, uint32_t ra,
                            uint32_t sp, uint32_t sp_limit)
{
    /*
     * For security consideration, set unused registers into ZERO;
     * and only necessary registers should be set here.
     */
    struct _pe_context_base *p_ctxa = (struct _pe_context_base *)sp;

    /*
     * Shift back SP to leave space for holding base context
     * since thread kicked off from exception return.
     */
    p_ctxa--;

    /* Take basic context at first. Leave FP context to hardware later.*/
    memset_m(p_ctxa, 0, sizeof(*p_ctxa));
    p_ctxa->r0 = r0;
    p_ctxa->ra = ra;
    p_ctxa->ra_lr = (uint32_t)_pe_exit_zone;
    p_ctxa->xpsr = XPSR_T32;

    memset_m(ctx, 0, sizeof(*ctx));
    ctx->ctxb.sp = (uint32_t)p_ctxa;
    ctx->ctxb.sp_limit = sp_limit;
    ctx->ctxb.lr = LR_UNPRIVILEGED;
}

/*
 * BaseContext (PSP) ->| r0 - r3  | SavedContext ->|r4 - r11         |
 * Pushed into caller  | r12      |                |PSP (BaseContext)|
 * stack by hardware   | lr_of_ra |                |PSP LIMIT        |
 *                     | ra       |                |lr               |
 *                     | xpsr     | Original MSP ->| xxxxxxxx        |
 *     Original PSP  ->| xxxxxxxx |                | xxxxxxxx        |
 *                     | xxxxxxxx |
 *
 * pendsv_do_schedule(r0): r0 -> SavedContext
 *
 * pendsv_do_schedule() update SavedContext into current thread and
 * replace next thread context into correct position and let it go.
 *
 * Currently TF-M does not support handler mode scheduling so take
 * background SP as PSP always.
 */
__attribute__((naked)) void PendSV_Handler(void)
{
    __ASM(
        "mrs     r0, psp                    \n"
        "mrs     r1, psplim                 \n"
        "push    {r0, r1, r2, lr}           \n"
        "push    {r4-r11}                   \n"
        "mov     r0, sp                     \n"
        "bl      pendsv_do_schedule         \n"
        "pop     {r4-r11}                   \n"
        "pop     {r0, r1, r2, lr}           \n"
        "msr     psp, r0                    \n"
        "msr     psplim, r1                 \n"
        "bx      lr                         \n"
    );
}

/* Reserved for future usage */
__attribute__((naked)) void MemManage_Handler(void)
{
    __ASM("b    .");
}

__attribute__((naked)) void BusFault_Handler(void)
{
    __ASM("b    .");
}
__attribute__((naked)) void UsageFault_Handler(void)
{
    __ASM("b    .");
}

