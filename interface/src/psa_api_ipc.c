/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "psa/client.h"
#include "psa_api_interface.h"
#include "tfm_psa_call_pack.h"
#include "sprt_partition_metadata_indicator.h"
#include "runtime_defs.h"

typedef psa_status_t (*psa_call_fn_t) (psa_handle_t handle,
                      uint32_t ctrl_param,
                      const psa_invec *in_vec,
                      psa_outvec *out_vec);
typedef psa_handle_t (*psa_connect_fn_t) (uint32_t sid, uint32_t version);
typedef psa_handle_t (*psa_close_fn_t) (psa_handle_t handle);
typedef psa_handle_t (*psa_version_fn_t) (uint32_t sid);
typedef psa_handle_t (*psa_framework_version_fn_t) (void);

psa_status_t tfm_psa_call_pack(psa_handle_t handle,
                               uint32_t ctrl_param,
                               const psa_invec *in_vec,
                               psa_outvec *out_vec)
{
    struct runtime_metadata_t *meta_p;

    meta_p = PART_METADATA();
    return ((psa_call_fn_t)(((struct psa_api_table_t *)meta_p->psa_api_table)->psa_call))(handle,
                                                                                ctrl_param, in_vec, out_vec);
}

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
psa_handle_t psa_connect(uint32_t sid, uint32_t version)
{
    struct runtime_metadata_t *meta_p;

    meta_p = PART_METADATA();
    return ((psa_connect_fn_t)(((struct psa_api_table_t *)meta_p->psa_api_table)->psa_connect))(sid, version);
}

void psa_close(psa_handle_t handle)
{
    struct runtime_metadata_t *meta_p;

    meta_p = PART_METADATA();
    ((psa_close_fn_t)(((struct psa_api_table_t *)meta_p->psa_api_table)->psa_close))(handle);
}
#endif

uint32_t psa_version(uint32_t sid)
{
    struct runtime_metadata_t *meta_p;

    meta_p = PART_METADATA();
    return ((psa_version_fn_t)(((struct psa_api_table_t *)meta_p->psa_api_table)->psa_version))(sid);
}

uint32_t psa_framework_version(void)
{
    struct runtime_metadata_t *meta_p;

    meta_p = PART_METADATA();
    return ((psa_framework_version_fn_t)
            (((struct psa_api_table_t *)meta_p->psa_api_table)->psa_framework_version))();
}
