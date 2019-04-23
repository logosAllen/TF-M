/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_secure_client_service_veneers.h"

#include "tfm_secure_client_service.h"
#include "secure_fw/core/tfm_secure_api.h"
#include "secure_fw/spm/spm_partition_defs.h"

#ifdef TFM_PSA_API
/*
 * Defines for SID and minor version number. These SIDs should align with the
 * value in service manifest file.
 */
#define TFM_SECURE_CLIENT_SFN_RUN_TESTS_SID     (0x0000F000)
#define TFM_SECURE_CLIENT_SFN_RUN_TESTS_MIN_VER (0x00000001)
#endif

__tfm_secure_gateway_attributes__
int32_t tfm_secure_client_service_veneer_run_tests(void)
{
#ifdef TFM_PSA_API
    psa_handle_t handle;
    psa_status_t status;

    handle = psa_connect(TFM_SECURE_CLIENT_SFN_RUN_TESTS_SID,
                         TFM_SECURE_CLIENT_SFN_RUN_TESTS_MIN_VER);
    if (handle <= 0) {
        return TFM_ERROR_GENERIC;
    }

    status = psa_call(handle, NULL, 0, NULL, 0);
    psa_close(handle);

    if (status != PSA_SUCCESS) {
        return TFM_ERROR_GENERIC;
    }
    return 0;
#else
    TFM_CORE_SFN_REQUEST(TFM_SP_SECURE_TEST_PARTITION_ID,
                         tfm_secure_client_service_sfn_run_tests,
                         0, 0, 0, 0);
#endif
}
