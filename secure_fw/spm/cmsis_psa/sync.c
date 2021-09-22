/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "cmsis.h"
#include "cmsis_compiler.h"

void cs_lock(void)
{
    IPSR_Type IPSR;

    IPSR.w = __get_IPSR();

    if (IPSR.b.ISR != 11) {
        __disable_irq();
    }
}

void cs_unlock(void)
{
    IPSR_Type IPSR;

    IPSR.w = __get_IPSR();

    if (IPSR.b.ISR != 11) {
        __enable_irq();
    }
}
