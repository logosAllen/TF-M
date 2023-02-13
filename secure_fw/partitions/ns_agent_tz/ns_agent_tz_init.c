/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "compiler_ext_defs.h"
#include "service_api.h"

/*
 * Initialization before launching NSPE (in C source).
 */
__used uint32_t ns_agent_tz_init_c(void)
{
    return tfm_core_get_ns_entry_point();
}
