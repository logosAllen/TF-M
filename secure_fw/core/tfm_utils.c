/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include "tfm_utils.h"
#include "tfm_spm_hal.h"

void tfm_core_panic(void)
{
    /*
     * According to PSA FF, it can be more appropriate for the SPM to restart
     * the entire system when a programmer error is detected in either the SPE
     * or NSPE.
     */
    tfm_spm_hal_system_reset();
}
