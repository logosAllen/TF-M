/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "compiler_ext_defs.h"
#include "psa/client.h"
#include "svc_num.h"
#include "tfm_psa_call_pack.h"

__naked uint32_t psa_framework_version_svc(void)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_FRAMEWORK_VERSION));
}

__naked uint32_t psa_version_svc(uint32_t sid)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_VERSION));
}

__naked psa_handle_t psa_connect_svc(uint32_t sid, uint32_t version)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_CONNECT));
}

__naked psa_status_t tfm_psa_call_pack_svc(psa_handle_t handle,
                                           uint32_t ctrl_param,
                                           const psa_invec *in_vec,
                                           psa_outvec *out_vec)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_CALL));
}

__naked void psa_close_svc(psa_handle_t handle)
{
    __asm volatile("svc     %0                              \n"
                   "bx      lr                              \n"
                   : : "I" (TFM_SVC_PSA_CLOSE));
}
