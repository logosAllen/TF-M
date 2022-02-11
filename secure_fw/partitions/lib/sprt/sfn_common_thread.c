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
    psa_signal_t signals;
    psa_msg_t msg;
    struct runtime_metadata_t *meta;
    struct sfn_signal_map_t *sfn_signal_map;
    sfn_init_fn_t *p_sfn_init;

    meta = METADATA_CAST(struct runtime_metadata_t *, MY_METADATA());
    p_sfn_init = (sfn_init_fn_t *)(meta + 1);
    sfn_signal_map = (struct sfn_signal_map_t *)(p_sfn_init + 1);

    if (*p_sfn_init && (*p_sfn_init)() != PSA_SUCCESS) {
        psa_panic();
    }

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        for (int i = 0; sfn_signal_map[i].sfn != 0 && signals != 0; i++) {
            if (signals & sfn_signal_map[i].signal) {
                psa_get(sfn_signal_map[i].signal, &msg);
                status = ((service_fn_t)sfn_signal_map[i].sfn)(&msg);
                psa_reply(msg.handle, status);
                signals &= ~(sfn_signal_map[i].signal);
            }
        }
    }
}
