/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_secure_client_service.h"
#include "test/framework/test_framework_integ_test.h"
#include "psa_client.h"
#include "psa_service.h"
#include "tfm_secure_client_service_signal.h"

/**
 * \brief Service initialisation function. No special initialisation is
 *        required.
 *
 * \return Returns 0 on success
 */
int32_t tfm_secure_client_service_init(void)
{
#ifdef TFM_PSA_API
    psa_signal_t signals = 0;
    psa_msg_t msg;

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & TFM_SECURE_CLIENT_SFN_RUN_TESTS_SIG) {
            psa_get(TFM_SECURE_CLIENT_SFN_RUN_TESTS_SIG, &msg);
            switch (msg.type) {
            case PSA_IPC_CONNECT:
                psa_reply(msg.handle, PSA_SUCCESS);
                break;
            case PSA_IPC_CALL:
                psa_reply(msg.handle,
                          tfm_secure_client_service_sfn_run_tests());
                break;
            case PSA_IPC_DISCONNECT:
                psa_reply(msg.handle, PSA_SUCCESS);
                break;
            default:
                /* cannot get here? [broken SPM]. TODO*/
                break;
            }
        } else {
            ; /* do nothing */
        }
    }
#endif
    return 0;
}

int32_t tfm_secure_client_service_sfn_run_tests(void)
{
    start_integ_test();
    return 0;
}
