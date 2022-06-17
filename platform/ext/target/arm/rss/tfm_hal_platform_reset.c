/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"

void tfm_hal_system_reset(void)
{
    struct rss_sysctrl_t *rss_sysctrl = (void *)RSS_SYSCTRL_BASE_S;

    __DSB();
    rss_sysctrl->swreset = 0x1u << 5;
    __DSB();

    while(1){
        __NOP();
    }
}
