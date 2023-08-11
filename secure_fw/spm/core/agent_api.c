/*
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "ffm/agent_api.h"

#include "ffm/psa_api.h"
#include "psa/error.h"
#include "tfm_multi_core.h"
#include "tfm_psa_call_pack.h"

psa_status_t agent_psa_call(psa_handle_t handle, uint32_t control,
                            const union  client_vectors  *vectors,
                            const struct client_params   *stateless_params)
{
    size_t in_num = PARAM_UNPACK_IN_LEN(control);
    size_t out_num = PARAM_UNPACK_OUT_LEN(control);
    int i, j;

    (void)stateless_params;

    /*
     * Validate the parameters.
     * SPM will reject overlapping vectors.
     * Note that the caller must pass a copy of the two vector arrays in its
     * own address space, so we don't need to check the arrays themselves or
     * make a copy to avoid TOCTOU attacks
     */
    for (int i = 0; i < in_num; i++) {
        if (tfm_has_access_to_region(vectors[i].in_vecs.base,
                                     vectors[i].in_vecs.len,
                                     MEM_CHECK_NONSECURE | MEM_CHECK_MPU_READ) != TFM_SUCCESS) {
            return PSA_ERROR_PROGRAMMER_ERROR;
        }
    }
    for (int j = 0; j < out_num; j++, i++) {
        if (tfm_has_access_to_region(vectors[i].out_vecs.base,
                                     vectors[i].out_vecs.len,
                                     MEM_CHECK_NONSECURE | MEM_CHECK_MPU_READWRITE) != TFM_SUCCESS) {
            return PSA_ERROR_PROGRAMMER_ERROR;
        }
    }

    /* For now, just call the non-agent API */
    return tfm_spm_client_psa_call(handle, control,
                                   vectors, &vectors[in_num]);
}

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1

psa_handle_t agent_psa_connect(uint32_t sid, uint32_t version,
                               int32_t ns_client_id, const void *client_data)
{
    (void)ns_client_id;
    (void)client_data;

    return tfm_spm_client_psa_connect(sid, version);
}

#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
