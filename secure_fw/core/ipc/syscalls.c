/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "psa_client.h"
#include "psa_service.h"
#include "syscalls.h"

/* Syscall for PSA Client APIs */
uint32_t syscall_psa_framework_version(void)
{
    return PSA_FRAMEWORK_VERSION;
}

uint32_t syscall_psa_version(uint32_t *args, bool ns_caller)
{
    return PSA_VERSION_NONE;
}

psa_handle_t syscall_psa_connect(uint32_t *args, bool ns_caller)
{
    return PSA_NULL_HANDLE;
}

psa_error_t syscall_psa_call(uint32_t *args, bool ns_caller)
{
    return PSA_SUCCESS;
}

void syscall_psa_close(uint32_t *args, bool ns_caller)
{
}

/* Syscall for PSA Service APIs */
uint32_t syscall_psa_wait_any(uint32_t *args)
{
    return 0;
}

uint32_t syscall_psa_wait_interrupt(uint32_t *args)
{
    return 0;
}

void syscall_psa_get(uint32_t *args)
{
}

int32_t syscall_psa_identity(uint32_t *args)
{
    return 0;
}

void syscall_psa_set_rhandle(uint32_t *args)
{
}

size_t syscall_psa_read(uint32_t *args)
{
    return 0;
}

size_t syscall_psa_skip(uint32_t *args)
{
    return 0;
}

void syscall_psa_write(uint32_t *args)
{
}

void syscall_psa_end(uint32_t *args)
{
}

void syscall_psa_notify(uint32_t *args)
{
}

void syscall_psa_clear(uint32_t *args)
{
}

void syscall_psa_eoi(uint32_t *args)
{
}
