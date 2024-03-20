/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "rse_subplatform_fatal_error.h"

extern uint32_t stdio_is_initialized;

#include <stdio.h>

void rse_subplatform_fatal_err(uint32_t err, void *sp)
{
    if (stdio_is_initialized) {
        printf("[ERR] Fatal error %08X (sp=%p)\r\n", err, sp);
    }
}
