/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include "tfm_log.h"
#include "uart_stdout.h"

void __assert_func(const char *file, int line, const char *func, const char *reason)
{
    if (!stdio_is_initialized()) {
        return;
    }

    ERROR("Assertion failed: (%s), file %s, line %d\n", reason, file, line);

    while (1) {
        ;
    }
}
