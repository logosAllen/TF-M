/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "idle_partition_defs.h"

uint8_t tfm_sp_idle_stack[IDLE_SP_STACK_SIZE] __attribute__((aligned(8)));

void tfm_idle_thread(void) {
    while (1) {
        __WFI();
    }
}
