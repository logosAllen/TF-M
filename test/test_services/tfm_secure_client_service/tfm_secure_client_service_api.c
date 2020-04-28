/*
 * Copyright (c) 2018-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_api.h"
#include "tfm_secure_client_service_api.h"
#ifdef TFM_PSA_API
#include "psa/client.h"
#include "psa_manifest/sid.h"
#else /* TFM_PSA_API */
#include "tfm_veneers.h"
#endif /* TFM_PSA_API */

int32_t tfm_secure_client_run_tests(void)
{
#ifdef TFM_PSA_API
    psa_handle_t handle;
    psa_status_t status;

    handle = psa_connect(TFM_SECURE_CLIENT_SFN_RUN_TESTS_SID,
                         TFM_SECURE_CLIENT_SFN_RUN_TESTS_VERSION);
    if (handle <= 0) {
        return TFM_ERROR_GENERIC;
    }

    status = psa_call(handle, PSA_IPC_CALL, NULL, 0, NULL, 0);
    psa_close(handle);

    if (status != PSA_SUCCESS) {
        return TFM_ERROR_GENERIC;
    }
#else
    uint32_t ctrl = MAKE_CALL_CTRL(0, 0,
                            (uint32_t)TFM_SECURE_CLIENT_SERVICE_SFN_RUN_TESTS);
    (void)tfm_sfc_call(ctrl, NULL, NULL);
#endif

    return 0;
}
