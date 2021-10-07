/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "current.h"
#include "tfm_psa_call_pack.h"
#include "ffm/backend.h"
#include "ffm/psa_api.h"
#include "psa/client.h"

#ifdef CONFIG_TFM_PSA_API_DIRECT_CALL

psa_handle_t psa_connect_direct(uint32_t sid, uint32_t version)
{
    struct partition_t *p_curr;
    psa_status_t stat;

    stat = tfm_spm_client_psa_connect(sid, version);

    p_curr = GET_CURRENT_COMPONENT();

    tfm_spm_partition_psa_reply(p_curr->p_msg->msg.handle, stat);

    return stat;
}

psa_status_t tfm_psa_call_pack_direct(psa_handle_t handle,
                                      uint32_t ctrl_param,
                                      const psa_invec *in_vec,
                                      psa_outvec *out_vec)
{
    struct partition_t *p_curr;
    psa_status_t stat;

    stat = tfm_spm_client_psa_call(handle, ctrl_param, in_vec, out_vec);

    p_curr = GET_CURRENT_COMPONENT();

    tfm_spm_partition_psa_reply(p_curr->p_msg->msg.handle, stat);

    return stat;
}

void psa_close_direct(psa_handle_t handle)
{
    struct partition_t *p_curr;

    tfm_spm_client_psa_close(handle);

    p_curr = GET_CURRENT_COMPONENT();

    tfm_spm_partition_psa_reply(p_curr->p_msg->msg.handle, PSA_SUCCESS);
}

#endif /* CONFIG_TFM_PSA_API_DIRECT_CALL */
