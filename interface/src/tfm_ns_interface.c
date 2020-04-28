/*
 * Copyright (c) 2017-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <stdint.h>
#include <stdbool.h>

#include "os_wrapper/mutex.h"

#include "tfm_api.h"
#include "tfm_ns_interface.h"
#ifndef TFM_PSA_API
#include "tfm_veneers.h"
#include "psa/client.h"
#endif

/**
 * \brief the ns_lock ID
 */
static void *ns_lock_handle = NULL;

#ifndef TFM_PSA_API
__attribute__((weak))
int32_t tfm_ns_sfc_dispatch(enum veneer_func_index_e index,
                            psa_invec *in_vec, uint32_t in_len,
                            psa_outvec *out_vec, uint32_t out_len)
{
    int32_t result;
    uint32_t ctrl = MAKE_CALL_CTRL(in_len, out_len, (uint32_t)index);

    /* TFM request protected by NS lock */
    if (os_wrapper_mutex_acquire(ns_lock_handle, OS_WRAPPER_WAIT_FOREVER)
            != OS_WRAPPER_SUCCESS) {
        return (int32_t)TFM_ERROR_GENERIC;
    }

    result = tfm_sfc_call(ctrl, in_vec, out_vec);

    if (os_wrapper_mutex_release(ns_lock_handle) != OS_WRAPPER_SUCCESS) {
        return (int32_t)TFM_ERROR_GENERIC;
    }

    return result;
}
#endif /* !defined(TFM_PSA_API) */

__attribute__((weak))
int32_t tfm_ns_interface_dispatch(veneer_fn fn,
                                  uint32_t arg0, uint32_t arg1,
                                  uint32_t arg2, uint32_t arg3)
{
    int32_t result;

    /* TFM request protected by NS lock */
    if (os_wrapper_mutex_acquire(ns_lock_handle, OS_WRAPPER_WAIT_FOREVER)
            != OS_WRAPPER_SUCCESS) {
        return (int32_t)TFM_ERROR_GENERIC;
    }

    result = fn(arg0, arg1, arg2, arg3);

    if (os_wrapper_mutex_release(ns_lock_handle) != OS_WRAPPER_SUCCESS) {
        return (int32_t)TFM_ERROR_GENERIC;
    }

    return result;
}

__attribute__((weak))
enum tfm_status_e tfm_ns_interface_init(void)
{
    void *handle;

    handle = os_wrapper_mutex_create();
    if (!handle) {
        return TFM_ERROR_GENERIC;
    }

    ns_lock_handle = handle;
    return TFM_SUCCESS;
}
