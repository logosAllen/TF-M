/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include <stdbool.h>

#include "tfm_plat_test.h"

#define NR_FP_REG                               (32U)

volatile uint32_t timer1_counter = 0;

#if (CONFIG_TFM_FP == 2)
/**
 * Check invalidation of FP registers.
 * Return:
 *   1 - FP registers are invalidated
 *   0 - FP registers are not invalidated
 */
#if defined (__GNUC__)
__attribute__((noinline))
#endif
bool is_fp_invalidated(void)
{
    static uint32_t fp_buffer[NR_FP_REG] = {0};
    uint32_t i;

    __asm volatile(
        "vstm      %0, {S0-S31}            \n"
        :
        :"r"(fp_buffer)
        :"memory"
    );

    for(i = 0; i < NR_FP_REG; i++) {
        if (fp_buffer[i] != 0){
            break;
        }
    }

    if (i == NR_FP_REG){
        return true;
    }

    return false;
}
#endif

void TIMER1_IRQHandler_C()
{
    timer1_counter++;
#if (CONFIG_TFM_FP >= 1)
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
