/*
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "ffm/agent_api.h"

#include "ffm/psa_api.h"
#include "current.h"

/*
 * TODO: These global variables will be replaced with
 * local storage mechanism after depended patches
 * are done. Before that, only ONE Mailbox NS Agent
 * is allowed in the system.
 */
int32_t ns_mailbox_client_id = 0;
const void *client_data = NULL;

psa_status_t tfm_spm_agent_psa_call(psa_handle_t handle,
                                     uint32_t ctrl_param,
                                     const struct client_vectors *vecs,
                                     const struct client_params *params)
{
    //TODO: memory check on vecs and params
    psa_status_t status;

    struct partition_t *curr_partition = GET_CURRENT_COMPONENT();
    if(!IS_NS_AGENT_MAILBOX(curr_partition->p_ldinf)) {
        tfm_core_panic();
    }

    ns_mailbox_client_id = params->ns_client_id;
    client_data = params->client_data;
    status = tfm_spm_client_psa_call(handle, ctrl_param,
                                     vecs->in_vec, vecs->out_vec);
    return status;
}

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1

psa_handle_t tfm_spm_agent_psa_connect(uint32_t sid, uint32_t version,
                                       const struct client_params *params)
{
    struct partition_t *curr_partition = GET_CURRENT_COMPONENT();
    if(!IS_NS_AGENT_MAILBOX(curr_partition->p_ldinf)) {
        tfm_core_panic();
    }

    ns_mailbox_client_id = params->ns_client_id;
    client_data = params->client_data;

    return tfm_spm_client_psa_connect(sid, version);
}

#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
