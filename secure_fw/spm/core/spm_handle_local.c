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

#define FIXED_STATIC_HANDLE    0x1000

/*********************** Connection handle conversion APIs *******************/

/*
 * A handle instance psa_handle_t allocated inside SPM is actually a memory
 * address among the handle pool. Return this handle to the client directly
 * exposes information of secure memory address. In this case, converting the
 * handle into another value does not represent the memory address to avoid
 * exposing secure memory directly to clients.
 */
psa_handle_t connection_to_handle(struct connection_t *p_connection)
{
    return FIXED_STATIC_HANDLE;
}

/*
 * This function converts a user handle into a corresponded handle instance.
 * The converted value is validated before returning, an invalid handle instance
 * is returned as NULL.
 */
struct connection_t *handle_to_connection(psa_handle_t handle)
{
    struct connection_t *p_connection;

    if (handle != FIXED_STATIC_HANDLE) {
        return NULL;
    }

    p_connection = (struct connection_t *)
                   (PSP_LIMIT - sizeof(struct connection_t));

    return p_connection;
}

/* Service handle management functions */
void spm_init_connection_space(void)
{
    /*
     * Space for connection will be directly allocated from stack
     * when calling spm_allocate_connection.
     */
}

struct connection_t *spm_allocate_connection(void)
{
    struct connection_t *static_handle;
#if PSA_FRAMEWORK_HAS_MM_IOVEC
    uint8_t i;
#endif

    static_handle = (struct connection_t *)arch_stack_allocate_bytes_from_top(sizeof(struct connection_t));

    if (!static_handle) {
        return NULL;
    }

    static_handle->status = TFM_HANDLE_STATUS_IDLE;
#if PSA_FRAMEWORK_HAS_MM_IOVEC
    for (i = 0; i < PSA_MAX_IOVEC; i++) {
        SET_IOVEC_UNACCESSED(static_handle, i);
    }
#endif

    return static_handle;
}

psa_status_t spm_validate_connection(const struct connection_t *handle)
{
    /* Check the handle address is valid */
    if (((uintptr_t)handle + sizeof(struct connection_t)) != PSP_LIMIT) {
        return SPM_ERROR_GENERIC;
    }

    return PSA_SUCCESS;
}

void spm_free_connection(struct connection_t *p_connection)
{
    arch_stack_free_bytes_from_top(sizeof(struct connection_t));
}
