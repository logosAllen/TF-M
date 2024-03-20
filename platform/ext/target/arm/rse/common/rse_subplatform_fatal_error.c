/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "rse_subplatform_fatal_error.h"

#include <stdio.h>

void rse_subplatform_fatal_err(char *file, size_t file_size, uint32_t line, void *sp)
{
        printf("[ERR] Fatal error at %.*s:%d (sp=%p)\r\n", file_size, file, file_size, sp);
}

void rse_subplatform_nonfatal_err(char *file, size_t file_size, uint32_t line, void *sp)
{
        printf("[WRN] Non-Fatal error at %.*s:%d (sp=%p)\r\n", file_size, file, file_size, sp);
}
