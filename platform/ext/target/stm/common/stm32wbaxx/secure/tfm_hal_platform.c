/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_hal_device_header.h"
#include "flash_layout.h"
#include "target_cfg.h"
#include "tfm_hal_platform.h"
#include "tfm_plat_defs.h"
#include "uart_stdout.h"

extern const struct memory_region_limits memory_regions;

/*void mock_tfm_shared_data(void)
{
    const uint32_t mock_data[] = {
        0x00c22016,   0x005b107f,   0x536301a5,   0x65044550,
        0x2e302e30,   0x20580530,   0xf5ca60b3,   0x946b8cc9,
        0xfa82482a,   0xef23489d,   0xefa966b1,   0xa34a6e6a, 
        0xed19197c,   0x49c0cc1f,   0x48536606,   0x36353241, 
        0x85205802,   0x9c2ad8ba,   0xea0169e5,   0xdc60df79, 
        0x55ddb61c,   0xc114989d,   0xff8643de,   0xe83029a1, 
        0x3fe76285,   0xa5005b10,   0x50536301,   0x32650445, 
        0x302e302e,   0xbf205805,   0x886fd8e6,   0x97fff426, 
        0xe6c496fb,   0x3e99c4fb,   0x56fc1946,   0xdf6aa25d,
        0x4829c334,   0x0638dc9a,   0x41485366,   0x02363532,
        0x03672058,   0x237f8271,   0x86e449d8,   0x45fc57fc, 
        0xcc71b7b3,   0xa57e99cc,   0xef6bb3f1,   0xc634e95a,
    };
    uint32_t *boot_data = (uint32_t*)BOOT_TFM_SHARED_DATA_BASE;
    memcpy(boot_data, mock_data, sizeof(mock_data));
}*/

FIH_RET_TYPE(enum tfm_hal_status_t) tfm_hal_platform_init(void)
{
    enum tfm_plat_err_t plat_err = TFM_PLAT_ERR_SYSTEM_ERR;

    //mock_tfm_shared_data();

    __enable_irq();
    stdio_init();

    plat_err = nvic_interrupt_target_state_cfg();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        FIH_RET(fih_int_encode(TFM_HAL_ERROR_GENERIC));
    }

    FIH_RET(fih_int_encode(TFM_HAL_SUCCESS));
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
