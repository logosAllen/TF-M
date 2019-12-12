/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_its_test_service_api.h"

#ifdef TFM_PSA_API
#include "psa/client.h"
#include "psa_manifest/sid.h"
#else
#include "tfm_veneers.h"
#endif

psa_status_t tfm_its_test_psa_its_get(psa_storage_uid_t uid)
{
    psa_invec in_vec[] = {
        { .base = &uid, .len = sizeof(uid) },
    };

#ifdef TFM_PSA_API
    psa_handle_t handle;
    psa_status_t status;

    handle = psa_connect(TFM_ITS_TEST_SID, TFM_ITS_TEST_VERSION);
    if (!PSA_HANDLE_IS_VALID(handle)) {
        return PSA_ERROR_GENERIC_ERROR;
    }

    status = psa_call(handle, PSA_IPC_CALL, in_vec, 1, NULL, 0);
    psa_close(handle);

    return status;
#else
    return tfm_tfm_its_test_its_get_veneer(in_vec, 1, NULL, 0);
#endif
}
