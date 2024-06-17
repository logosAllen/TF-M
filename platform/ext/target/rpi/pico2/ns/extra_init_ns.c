/*
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
/*
 * Copyright (c) 2024 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include "hardware/clocks.h"

#include "stdint.h"
#include "system_RP2350.h"

void copy_zero_tables(void) {
    typedef struct {
        uint32_t const* src;
        uint32_t* dest;
        uint32_t  wlen;
    } __copy_table_t;

    typedef struct {
        uint32_t* dest;
        uint32_t  wlen;
    } __zero_table_t;

    extern const __copy_table_t __copy_table_start__;
    extern const __copy_table_t __copy_table_end__;
    extern const __zero_table_t __zero_table_start__;
    extern const __zero_table_t __zero_table_end__;

    for (__copy_table_t const* pTable = &__copy_table_start__; pTable < &__copy_table_end__; ++pTable) {
        for(uint32_t i=0u; i<pTable->wlen; ++i) {
            pTable->dest[i] = pTable->src[i];
        }
    }

    for (__zero_table_t const* pTable = &__zero_table_start__; pTable < &__zero_table_end__; ++pTable) {
        for(uint32_t i=0u; i<pTable->wlen; ++i) {
            pTable->dest[i] = 0u;
        }
    }
}

void __weak hard_assertion_failure(void) {
    panic("Hard assert");
}


void runtime_init(void) {
    copy_zero_tables();

    /* These are already configured by the Secure side, just fill the array */
    clock_set_reported_hz(clk_ref, XOSC_KHZ * KHZ);
    clock_set_reported_hz(clk_sys, SYS_CLK_KHZ * KHZ);
    clock_set_reported_hz(clk_peri, SYS_CLK_KHZ * KHZ);
    clock_set_reported_hz(clk_hstx, SYS_CLK_KHZ * KHZ);
    clock_set_reported_hz(clk_usb, USB_CLK_KHZ * KHZ);
    clock_set_reported_hz(clk_adc, USB_CLK_KHZ * KHZ);

    SystemInit();
}