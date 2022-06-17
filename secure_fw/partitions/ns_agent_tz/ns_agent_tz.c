/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "security_defs.h"
#include "tfm_hal_device_header.h"
#include "tfm_hal_platform.h"
#include "utilities.h"

typedef void (*nsfptr_t)(void) __attribute__((cmse_nonsecure_call));

void ns_agent_tz_main(void)
{
    nsfptr_t ns_entry;

    /* SCB_NS.VTOR points to the Non-secure vector table base address */
    SCB_NS->VTOR = tfm_hal_get_ns_VTOR();

    /* Setups Main stack pointer of the non-secure code */
    __TZ_set_MSP_NS(tfm_hal_get_ns_MSP());

    ns_entry = (nsfptr_t)cmse_nsfptr_create(tfm_hal_get_ns_entry_point());

    ns_entry();

    tfm_core_panic();
}
