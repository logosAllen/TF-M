/*
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "ffm/agent_api.h"

#include "ffm/psa_api.h"
#include "tfm_arch.h"
#include "current.h"

#define LOCAL_STORAGE_SIZE   sizeof(struct client_params)


static uint32_t set_sp_limit(bool upper)
{
    uint32_t splim;

    if (__get_active_exc_num() == EXC_NUM_THREAD_MODE) {
        splim = tfm_arch_get_psplim();
        splim = (upper ? splim + LOCAL_STORAGE_SIZE:
                            splim - LOCAL_STORAGE_SIZE);
        tfm_arch_set_psplim(splim);
    } else {
        splim = tfm_arch_get_msplim();
        splim = (upper ? splim + LOCAL_STORAGE_SIZE:
                            splim - LOCAL_STORAGE_SIZE);
        tfm_arch_set_msplim(splim);
    }
    return splim;
}
/*
 * Store the ns_client_id and client_data info into the stack top.
 */
static void set_local_storage(const struct client_params *params)
{
    uint32_t splim;

    splim = set_sp_limit(true);
    *(int32_t *)splim = params->ns_client_id;
    *(uint32_t *)(splim + 4) = (uint32_t)params->client_data;
}

struct client_params * get_local_storage(void)
{
    uint32_t splim;

    if (__get_active_exc_num() == EXC_NUM_THREAD_MODE) {
        splim = tfm_arch_get_psplim();
    } else {
        splim = tfm_arch_get_msplim();
    }
    return (struct client_params *)(splim - LOCAL_STORAGE_SIZE);
}

static void free_local_storage(void)
{

    (void)set_sp_limit(false);
}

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
    set_local_storage(params);
    status = tfm_spm_client_psa_call(handle, ctrl_param,
                                     vecs->in_vec, vecs->out_vec);
    free_local_storage();
    return status;
}

void agent_api_message_postproc(psa_msg_t *msg)
{
    struct client_params *params;

    params = get_local_storage();
    msg->client_id = params->ns_client_id;
    msg->rhandle = params->client_data;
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
