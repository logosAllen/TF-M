/*
 * Copyright (c) 2018-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "compiler_ext_defs.h"
#include "internal_status_code.h"
#include "spm.h"
#include "tfm_arch.h"

#ifdef CONFIG_TFM_CONN_HANDLE_MAX_NUM
#pragma message("CONFIG_TFM_CONN_HANDLE_MAX_NUM is not used in SFN model without connection-based services.")
#endif

#define FIXED_STATIC_HANDLE    ((psa_handle_t)0x1000)

/*********************** Connection handle conversion APIs *******************/

/*
 * A connection instance connection_t allocated inside SPM is actually a memory
 * address in PSP stack. Return this connection to the client directly
 * exposes information of secure memory address. In this case, converting the
 * connection into another handle value does not represent the memory address
 * to avoid exposing secure memory directly to clients.
 * Since the current connection can always be calculated from the address of
 * PSP stack top, it is good enough to return a fixed static handle value to client.
 */
psa_handle_t connection_to_handle(struct connection_t *p_connection)
{
    (void)p_connection;

    return FIXED_STATIC_HANDLE;
}

struct connection_t *handle_to_connection(psa_handle_t handle)
{
    struct connection_t *p_connection;

    if (handle != FIXED_STATIC_HANDLE) {
        return NULL;
    }

    p_connection = (struct connection_t *)arch_thread_stack_last_allocated(
                                                        sizeof(*p_connection));

    return p_connection;
}

/* Service handle management functions */
void spm_init_connection_space(void)
{
    /*
     * No initialization is required for local handle,
     * because space for connection will be directly allocated
     * from stack when calling spm_allocate_connection.
     */
}

struct connection_t *spm_allocate_connection(void)
{
    return (struct connection_t *)arch_thread_stack_toplimit_alloca(
                                                sizeof(struct connection_t));
}

psa_status_t spm_validate_connection(const struct connection_t *p_connection)
{
    /* Connection address is always calculated from PSPLIM. No need to validate here. */
    return PSA_SUCCESS;
}

void spm_free_connection(struct connection_t *p_connection)
{
    arch_thread_stack_toplimit_freeca(sizeof(*p_connection));
}
