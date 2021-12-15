/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "async_api.h"
#include "compiler_ext_defs.h"
#include "critical_section.h"
#include "spm_ipc.h"
#include "svc_num.h"
#include "utilities.h"
#include "psa/client.h"
#include "psa/error.h"

psa_status_t tfm_async_wait_reply(psa_handle_t handle)
{
    psa_status_t ret;
    struct critical_section_t cs_assert = CRITICAL_SECTION_STATIC_INIT;

    /* Invalid handle means it is a status code */
    if (!PSA_HANDLE_IS_VALID(handle)) {
        return (psa_status_t)handle;
    }

    /* Query once to check if waiting is needed. */
    ret = tfm_spm_async_poll_status(handle);

    /*
     * If waiting it needed, enter idle state. Disable interrupt and poll
     * result, this can avoid data synchronization issue.
     */
    while (ret == TFM_STATUS_POLL_AGAIN) {
        CRITICAL_SECTION_ENTER(cs_assert);
        ret = tfm_spm_async_poll_status(handle);
        if (ret == TFM_STATUS_POLL_AGAIN) {
            __WFI();
        }
        CRITICAL_SECTION_LEAVE(cs_assert);
    }

    return ret;
}
