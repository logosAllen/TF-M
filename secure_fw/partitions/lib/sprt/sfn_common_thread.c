/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "runtime_defs.h"
#include "sprt_partition_metadata_indicator.h"

#include "psa/error.h"
#include "psa/service.h"

void common_sfn_thread(void)
{
    psa_status_t status;
    psa_signal_t sig_asserted, sig;
    psa_msg_t msg;
    struct runtime_metadata_t *meta;
    service_fn_t *p_sfn_table;
    sfn_init_fn_t *p_sfn_init;

    meta = METADATA_CAST(struct runtime_metadata_t *, MY_METADATA());
    p_sfn_init = (sfn_init_fn_t *)(meta + 1);
    p_sfn_table = (service_fn_t *)(p_sfn_init + 1);

    if (*p_sfn_init && (*p_sfn_init)() != PSA_SUCCESS) {
        psa_panic();
    }

    while (1) {
        sig_asserted = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        for (int i = 0; sig_asserted != 0 && p_sfn_table[i] != 0; i++) {
            sig = 1 << i; /* Corresponding signal for p_sfn_table[i] */
            if (sig_asserted & sig) {
                psa_get(sig, &msg);
                status = ((service_fn_t)p_sfn_table[i])(&msg);
                psa_reply(msg.handle, status);
                sig_asserted &= ~sig;
            }
        }
    }
}
