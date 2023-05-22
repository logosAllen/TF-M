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
#include "ffm/psa_api.h"

#ifdef CONFIG_TFM_CONN_HANDLE_MAX_NUM
#pragma message("CONFIG_TFM_CONN_HANDLE_MAX_NUM is not used in SFN model without connection-based services.")
#endif

#define FIXED_STATIC_HANDLE    ((psa_handle_t)0x1000)

static inline void *alloc_conn_from_stack_top(size_t size)
{
    uint32_t stack_top = tfm_arch_get_psplim();

    /* Bits [2:0] of PSPLIM are reserved in v8m, so PSPLIM has to be 8 bytes aligned. */
    tfm_arch_set_psplim((stack_top + size + 7) & ~0x7);

    /*
     * The allocated space will be more than required if "size" is not a multiple of 8.
     * To make sure the accurate size of allocated space,
     * returned pointer should be "new PSPLIM - size".
     */
    return (void *)(tfm_arch_get_psplim() - size);
}

static inline void free_conn_from_stack_top(size_t size)
{
    uint32_t stack_top = tfm_arch_get_psplim();

    tfm_arch_set_psplim(stack_top - size);
}

/*********************** Connection handle conversion APIs *******************/

/*
 * A connection instance connection_t allocated inside SPM is actually a memory
 * address in PSP stack. Return this connection to the client directly
 * exposes information of secure memory address. In this case, converting the
 * connection into another handle value does not represent the memory address
 * to avoid exposing secure memory directly to clients.
 * When TF-M is under SFN model and all services are stateless, the procedure
 * is function-call-like. Connection is allocated on PSP stack top before
 * service routine and freed by stack-popping after its lifecycle ends.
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

    p_connection = (struct connection_t *)(tfm_arch_get_psplim() - sizeof(struct connection_t));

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
    struct connection_t *p_connection;
#if PSA_FRAMEWORK_HAS_MM_IOVEC
    uint8_t iovec_idx;
#endif

    p_connection = (struct connection_t *)alloc_conn_from_stack_top(sizeof(struct connection_t));

    if (!p_connection) {
        return NULL;
    }

#if PSA_FRAMEWORK_HAS_MM_IOVEC
    for (iovec_idx = 0; iovec_idx < PSA_MAX_IOVEC; iovec_idx++) {
        SET_IOVEC_UNACCESSED(p_connection, iovec_idx);
    }
#endif

    p_connection->status = TFM_HANDLE_STATUS_IDLE;

    return p_connection;
}

psa_status_t spm_validate_connection(const struct connection_t *p_connection)
{
    /* Check the connection address is valid */
    if (((uintptr_t)p_connection + sizeof(struct connection_t)) != tfm_arch_get_psplim()) {
        return SPM_ERROR_GENERIC;
    }

    return PSA_SUCCESS;
}

void spm_free_connection(struct connection_t *p_connection)
{
    free_conn_from_stack_top(sizeof(struct connection_t));
}
