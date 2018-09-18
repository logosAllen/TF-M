/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "platform_retarget.h"
#include "platform_retarget_dev.h"
#include "timer_cmsdk_drv.h"
#include "platform/include/tfm_plat_defs.h"
#include "tfm_plat_test.h"

#define TIMER_RELOAD_VALUE (128*1024*1024)
#define USERLED_MASK       (0x3)

uint32_t led_status
    TFM_LINK_SET_RW_IN_PARTITION_SECTION("TFM_SP_CORE_TEST")
    = 0xfc3a596;

void tfm_wait_user_button_pressed(void)
{
    volatile uint32_t counter = 10000;
    while (counter)
    {
        --counter;
    }
}

void tfm_wait_user_button_released(void)
{
    volatile uint32_t counter = 10000;
    while (counter)
    {
        --counter;
    }
}

uint32_t tfm_test_get_led_status(void)
{
    return led_status;
}

void tfm_test_set_led_status(uint32_t status)
{
    led_status = status & USERLED_MASK;
}

uint32_t tfm_test_get_userled_mask(void)
{
    return USERLED_MASK;
}

void tfm_test_timer_init(void)
{
    timer_cmsdk_init(&CMSDK_TIMER0_DEV_S);
}

int32_t tfm_test_timer_is_initialized(void)
{
    return timer_cmsdk_is_initialized(&CMSDK_TIMER0_DEV_S);
}

void tfm_test_timer_enable(void)
{
    timer_cmsdk_enable(&CMSDK_TIMER0_DEV_S);
}

void tfm_test_timer_disable(void)
{
    timer_cmsdk_disable(&CMSDK_TIMER0_DEV_S);
}

void tfm_test_timer_set_reload_value(void)
{
    timer_cmsdk_set_reload_value(&CMSDK_TIMER0_DEV_S, TIMER_RELOAD_VALUE);
}

void tfm_test_timer_enable_interrupt(void)
{
    timer_cmsdk_enable_interrupt(&CMSDK_TIMER0_DEV_S);
}

void tfm_test_timer_disable_interrupt(void)
{
    timer_cmsdk_disable_interrupt(&CMSDK_TIMER0_DEV_S);
}

void test_timer_clear_interrupt(void)
{
    timer_cmsdk_clear_interrupt(&CMSDK_TIMER0_DEV_S);
}

