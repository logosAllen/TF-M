/*
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <stdint.h>
#include "psa/lifecycle.h"
#include "compiler_ext_defs.h"
#include "svc_num.h"

__naked uint32_t psa_rot_lifecycle_state_svc(void)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_LIFECYCLE));
}
