/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdio.h>
#include "os_wrapper/mutex.h"

#include "tfm_api.h"
#include "tfm_multi_core_api.h"
#include "tfm_ns_mailbox.h"

void *ns_lock_handle = NULL;
__attribute__ ((aligned(4))) static struct ns_mailbox_queue_t ns_mailbox_queue;

enum tfm_status_e tfm_ns_interface_init(void)
{
    /* Sync with secure core */
    if (tfm_platform_ns_wait_for_s_cpu_ready()) {
        printf("Error sync'ing with secure core.");

        /* Avoid undefined behavior after multi-core sync-up failed */
        for (;;) {
        }
    }

    /* Multi-core mailbox initialization */
    if (mailbox_init(&ns_mailbox_queue) != TFM_SUCCESS) {
        printf("Failed to initialize multi-core mailbox");

        /* Avoid undefined behavior after multi-core sync-up failed */
        for (;;) {
        }
    }

    /* Mutex wrapper initialization */
    ns_lock_handle = os_wrapper_mutex_create();
    if (!ns_lock_handle) {
        printf("Failed to initialize Mutex wrapper");
        return TFM_ERROR_GENERIC;
    }

    return TFM_SUCCESS;
}
