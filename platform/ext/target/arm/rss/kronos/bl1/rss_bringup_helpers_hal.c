/*
 * Copyright (c) 2023-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "rss_bringup_helpers_hal.h"

uint32_t rss_bringup_helpers_hal_get_pins_offset()
{
    /* FIXME set this properly */
    return 0;
}

uintptr_t rss_bringup_helpers_hal_get_vm0_exec_address()
{
    /* FIXME set this properly */
    return VM0_BASE_S;
}

uintptr_t rss_bringup_helpers_hal_get_qpsi_exec_address()
{
    /* FIXME set this properly */
    return FLASH_BASE_ADDRESS;
}

uintptr_t rss_bringup_helpers_hal_get_side_band_exec_address()
{
    /* FIXME set this properly */
    return 0;
}
