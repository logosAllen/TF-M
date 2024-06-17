/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_hal_device_header.h"
#include "common_target_cfg.h"
#include "tfm_hal_platform.h"
#include "uart_stdout.h"
#include "region.h"
#include "region_defs.h"
#include "pico/bootrom.h"

#if defined(TFM_PARTITION_SLIH_TEST) || defined(TFM_PARTITION_FLIH_TEST)
#include "hardware/irq.h"
extern void tfm_plat_test_secure_timer_irq_handler(void);
#endif

/* The section names come from the scatter file */
REGION_DECLARE(Load$$LR$$, LR_NS_PARTITION, $$Base);
REGION_DECLARE(Image$$, ER_VENEER, $$Base);
REGION_DECLARE(Image$$, VENEER_ALIGN, $$Limit);
#ifdef BL2
REGION_DECLARE(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base);
#endif /* BL2 */

const struct memory_region_limits memory_regions = {
    .non_secure_code_start =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base) +
        BL2_HEADER_SIZE,

    .non_secure_partition_base =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base),

    .non_secure_partition_limit =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_NS_PARTITION, $$Base) +
        NS_PARTITION_SIZE - 1,

    .veneer_base =
        (uint32_t)&REGION_NAME(Image$$, ER_VENEER, $$Base),

    .veneer_limit =
        (uint32_t)&REGION_NAME(Image$$, VENEER_ALIGN, $$Limit) - 1,

#ifdef BL2
    .secondary_partition_base =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base),

    .secondary_partition_limit =
        (uint32_t)&REGION_NAME(Load$$LR$$, LR_SECONDARY_PARTITION, $$Base) +
        SECONDARY_PARTITION_SIZE - 1,
#endif /* BL2 */
};

enum tfm_hal_status_t tfm_hal_platform_init(void)
{
    stdio_init();

#if defined(TFM_PARTITION_SLIH_TEST) || defined(TFM_PARTITION_FLIH_TEST)
    irq_set_exclusive_handler(0, tfm_plat_test_secure_timer_irq_handler);
#endif

    __enable_irq();
    return TFM_HAL_SUCCESS;
}

uint32_t tfm_hal_get_ns_VTOR(void)
{
    return memory_regions.non_secure_code_start;
}

uint32_t tfm_hal_get_ns_MSP(void)
{
    return *((uint32_t *)memory_regions.non_secure_code_start);
}

uint32_t tfm_hal_get_ns_entry_point(void)
{
    return *((uint32_t *)(memory_regions.non_secure_code_start + 4));
}

void tfm_hal_system_reset(void)
{
    /* TODO once RESET chapter is completed */
    uint32_t delay_ms = 10;
    uint32_t pc = 0x1; /* Intial program counter (PC) to start executing at */
    uint32_t sp = 0x20000000 ; /* initial stack pointer */
    rom_reboot_fn rom_reboot_func =
        (rom_reboot_fn)rom_func_lookup_inline(ROM_FUNC_REBOOT);

    rom_reboot_func(0x100, delay_ms, pc, sp);

}

void tfm_hal_system_halt(void)
{
    __disable_irq();

    while (1) {
        __WFE();
    }

    /* TODO halt core1 as well */

}

int32_t tfm_hal_random_init(void)
{

}

int32_t tfm_hal_random_generate(uint8_t *rand, size_t size)
{

}

