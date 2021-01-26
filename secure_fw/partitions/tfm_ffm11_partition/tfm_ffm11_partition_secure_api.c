/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "tfm_ffm11_partition_secure_api.h"
#include "psa/client.h"
#include "psa_manifest/sid.h"

__attribute__((section("SFN")))
psa_status_t tfm_ffm11_partition_call(psa_handle_t handle, uint32_t arg)
{
    psa_status_t status;
    psa_invec in_vec[] = {
        { .base = &arg, .len = sizeof(arg) },
    };

    if (!PSA_HANDLE_IS_VALID(handle)) {
        return PSA_HANDLE_TO_ERROR(handle);
    }
    status = psa_call(handle, PSA_IPC_CALL, in_vec, 1, NULL, 0);

    return status;
}
