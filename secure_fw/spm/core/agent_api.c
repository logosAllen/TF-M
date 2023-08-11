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
    (void)stateless_params;

    /*
     * A '&' and '->' combination does not perform a real deference
     * but just address operations so memory check can be skipped.
     */
    return tfm_spm_client_psa_call(handle, control,
                                   &vectors->in_vecs,
                                   &vectors->out_vecs);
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
