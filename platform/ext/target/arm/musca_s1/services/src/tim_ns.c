/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "tim.h"

volatile uint32_t timer1_counter = 0;

extern void tfm_plat_test_non_secure_timer_set_reload_value(uint32_t value);
extern void tfm_plat_test_non_secure_timer_stop(void);

__attribute__((naked)) uint32_t is_fp_invalidated(void)
{
    __asm volatile(
        "push      {lr}                    \n"
        "mov       r3, #1                  \n"
        "mov       r2, #0                  \n"
#if (TFM_SYSTEM_FP_NS >= 1)
        "vadd.f32  s2, s1, s0              \n"
        "vadd.f32  s4, s3, s2              \n"
        "vadd.f32  s6, s5, s4              \n"
        "vadd.f32  s8, s7, s6              \n"
        "vadd.f32  s10, s9, s8              \n"
        "vadd.f32  s12, s11, s10            \n"
        "vadd.f32  s14, s13, s12           \n"
        "vadd.f32  s16, s15, s14           \n"
        "vadd.f32  s18, s17, s16           \n"
        "vadd.f32  s20, s19, s18           \n"
        "vadd.f32  s22, s21, s20           \n"
        "vadd.f32  s24, s23, s22           \n"
        "vadd.f32  s26, s25, s24           \n"
        "vadd.f32  s28, s27, s26           \n"
        "vadd.f32  s30, s29, s28           \n"
        "vadd.f32  s31, s29, s30           \n"
        "vcmp.f32  s31, #0.0               \n"
        "vmrs      APSR_nzcv, fpscr        \n"
        "beq       cleaned                 \n"
        "mov       r3, r2                  \n"
#endif
        "cleaned:                          \n"
        "mov       r0, r3                  \n"
        "pop       {pc}                    \n"
    );
}

void TIMER1_IRQHandler_C()
{
    timer1_counter++;
#if (TFM_SYSTEM_FP_NS >= 1)
    /* Check whether FP regs is invalidated */
    if (is_fp_invalidated()) {
        tfm_plat_test_non_secure_timer_set_reload_value(0xDEADBEEF);
    } else {
        tfm_plat_test_non_secure_timer_set_reload_value(0xBEEFDEAD);
    }
    tfm_plat_test_non_secure_timer_stop();
#else
    tfm_plat_test_non_secure_timer_set_reload_value(0xDEADBEEF);
    tfm_plat_test_non_secure_timer_stop();
#endif
}
