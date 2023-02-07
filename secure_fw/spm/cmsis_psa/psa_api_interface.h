/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSA_API_INTERFACE_H__
#define __PSA_API_INTERFACE_H__

#include "psa_config.h"
#include "psa/client.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef psa_status_t (*psa_call_fn_t) (psa_handle_t handle,
                                       uint32_t ctrl_param,
                                       const psa_invec *in_vec,
                                       psa_outvec *out_vec);
typedef psa_handle_t (*psa_connect_fn_t) (uint32_t sid, uint32_t version);
typedef void (*psa_close_fn_t) (psa_handle_t handle);
typedef uint32_t (*psa_version_fn_t) (uint32_t sid);
typedef uint32_t (*psa_framework_version_fn_t) (void);

struct psa_api_table_t {
    psa_call_fn_t psa_call;
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    psa_connect_fn_t psa_connect;
    psa_close_fn_t psa_close;
#endif
    psa_version_fn_t psa_version;
    psa_framework_version_fn_t psa_framework_version;
};

psa_status_t tfm_psa_call_pack_svc(psa_handle_t handle,
                                   uint32_t ctrl_param,
                                   const psa_invec *in_vec,
                                   psa_outvec *out_vec);

psa_status_t tfm_psa_call_pack_cross(psa_handle_t handle,
                                     uint32_t ctrl_param,
                                     const psa_invec *in_vec,
                                     psa_outvec *out_vec);

psa_handle_t psa_connect_svc(uint32_t sid, uint32_t version);
psa_handle_t psa_connect_cross(uint32_t sid, uint32_t version);
void psa_close_svc(psa_handle_t handle);
void psa_close_cross(psa_handle_t handle);
uint32_t psa_version_svc(uint32_t sid);
uint32_t psa_version_cross(uint32_t sid);
uint32_t psa_framework_version_svc(void);
uint32_t psa_framework_version_cross(void);

#ifdef __cplusplus
}
#endif

#endif /* __PSA_API_INTERFACE_H__ */
