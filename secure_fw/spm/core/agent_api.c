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
#include "internal_status_code.h"
#include "tfm_multi_core.h"
#include "tfm_psa_call_pack.h"
#include "current.h"

psa_status_t tfm_spm_agent_psa_call(psa_handle_t handle,
                                    uint32_t control,
                                    const struct client_params_t *params,
                                    const void *client_data_stateless)
{
    (void)client_data_stateless;

    return tfm_spm_client_psa_call(handle, control,
                                   params->p_invecs, params->p_outvecs);
}

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1

psa_handle_t tfm_spm_agent_psa_connect(uint32_t sid, uint32_t version,
                                       int32_t ns_client_id,
                                       const void *client_data)
{
    (void)ns_client_id;
    (void)client_data;

    struct partition_t *curr_partition = GET_CURRENT_COMPONENT();

    if (!IS_NS_AGENT_MAILBOX(curr_partition->p_ldinf)) {
        tfm_core_panic();
    }

    return tfm_spm_client_psa_connect(sid, version);
}

#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
