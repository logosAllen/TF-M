/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "platform_irq.h"
#include "uart_stdout.h"
#include "Driver_USART.h"
#include "test_interrupt.h"

int32_t tfm_ns_platform_init (void)
{
    /* Register FPU non-secure test interrupt handler */
    NVIC_SetVector(TFM_FPU_NS_TEST_IRQn, (uint32_t)TFM_FPU_NS_TEST_Handler);

    /* Enable FPU non-secure test interrupt */
    NVIC_EnableIRQ(TFM_FPU_NS_TEST_IRQn);

    stdio_init();

    return ARM_DRIVER_OK;
}
