/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_scheduler_lock.h"

#define SCB_ICSR_ADDR                    (0xE000ED04UL)
#define SCB_ICSR_PENDSVSET_BIT           (0x10000000UL)

    .syntax unified
    .section ER_TFM_CODE
    .text
    .thumb
    .thumb_func
    .align  2

    .word scheduler_lock

    .global arch_acquire_sched_lock
    .func arch_acquire_sched_lock, arch_acquire_sched_lock
    .type arch_acquire_sched_lock %function
arch_acquire_sched_lock:
    ldr    r0, =scheduler_lock
    movs   r1, SCHEDULER_LOCKED
    str    r1, [r0, #0]
    dsb    #0xf
    bx     lr
    .endfunc

    .global arch_release_sched_lock
    .func arch_release_sched_lock, arch_release_sched_lock
    .type arch_release_sched_lock %function
arch_release_sched_lock:
    ldr    r1, =scheduler_lock
    ldr    r0, [r1, #0]
    /* Unlock scheduler */
    movs   r2, SCHEDULER_UNLOCKED
    str    r2, [r1, #0]
    dsb    #0xf
    bx     lr
    .endfunc

/* Caution: Keep 'uint32_t' always for collecting thread return values! */
    .global tfm_arch_trigger_pendsv
    .func tfm_arch_trigger_pendsv, tfm_arch_trigger_pendsv
    .type tfm_arch_trigger_pendsv %function
tfm_arch_trigger_pendsv:
    ldr     r0, =scheduler_lock
    ldr     r2, [r0, #0]
    cmp     r2, SCHEDULER_UNLOCKED
    /* Skip PendSV if scheduler is locked and mark scheduling attempted. */
    bne     mark_schedule_attempted_and_exit
    ldr     r0, =SCB_ICSR_ADDR
    ldr     r1, =SCB_ICSR_PENDSVSET_BIT
    str     r1, [r0, #0]
    dsb     #0xf
    isb
    bx      lr

mark_schedule_attempted_and_exit:
    movs    r2, SCHEDULER_ATTEMPTED
    str     r2, [r0, #0]
    dsb     #0xf
    bx      lr
    .endfunc

    .end
