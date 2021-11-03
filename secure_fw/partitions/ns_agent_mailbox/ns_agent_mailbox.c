/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "psa/service.h"
#include "psa_manifest/ns_agent_mailbox.h"
#include "tfm_hal_multi_core.h"
#include "tfm_multi_core.h"
#include "tfm_rpc.h"
#include "tfm_sp_log.h"
#include "tfm_spm_hal.h"

/* TODO These are platform-specific declarations,
 * copied for now from platform_multicore.h
 */
#define PSA_CLIENT_CALL_REQ_MAGIC        (0xA5CF50C6)
int platform_mailbox_fetch_msg_data(uint32_t *data_ptr);

static void boot_ns_core(void)
{
    /* Boot up non-secure core */
    LOG_DBGFMT("Enabling non-secure core...\r\n");

    tfm_hal_boot_ns_cpu(tfm_spm_hal_get_ns_VTOR());
    tfm_hal_wait_for_ns_cpu_ready();
}

void ns_agent_mailbox_entry(void)
{
    psa_signal_t signals = 0;
    uint32_t magic;

    boot_ns_core();

    tfm_inter_core_comm_init();

    psa_irq_enable(MAILBOX_SIGNAL);

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & MAILBOX_SIGNAL) {
            /* Read from mailbox */
            platform_mailbox_fetch_msg_data(&magic);
            if (magic == PSA_CLIENT_CALL_REQ_MAGIC) {
                tfm_rpc_client_call_handler();
            }
            psa_eoi(MAILBOX_SIGNAL);
        } else {
            psa_panic();
        }
    }
}
