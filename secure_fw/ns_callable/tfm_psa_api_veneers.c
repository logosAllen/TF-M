/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdbool.h>
#include <stdio.h>
#include "psa/client.h"
#include "psa/service.h"
#include "secure_utilities.h"
#include "tfm_arch.h"
#include "tfm_secure_api.h"
#include "tfm_api.h"
#include "tfm_svcalls.h"

/* Veneer implementation */

/*
 * Macro definition for veneer calling SVC.
 * SVC to core directly before touch stack due to:
 * - Re-entrant detection bases on stack information.
 * - SVC here stores the current xPSR into stack and recover it back while
 *   exception returns, no leakage of secure state information and no
 *   interference between two sides.
 */
#define VENEER_TO_SVC(svcnum)                   \
        __ASM volatile("SVC %0           \n"    \
                       "BXNS LR          \n"    \
                       : : "I" (svcnum));

/* FixMe: these functions need to have different attributes compared to those
 * legacy veneers which may be called by secure partitions.
 * They won't call legacy SFN but instead will be handlers for TF-M
 */

__tfm_psa_secure_gateway_attributes__
uint32_t tfm_psa_framework_version_veneer(void)
{
    VENEER_TO_SVC(TFM_SVC_PSA_FRAMEWORK_VERSION);
}

__tfm_psa_secure_gateway_attributes__
uint32_t tfm_psa_version_veneer(uint32_t sid)
{
    VENEER_TO_SVC(TFM_SVC_PSA_VERSION);
}

__tfm_psa_secure_gateway_attributes__
psa_handle_t tfm_psa_connect_veneer(uint32_t sid, uint32_t version)
{
    VENEER_TO_SVC(TFM_SVC_PSA_CONNECT);
}

__tfm_psa_secure_gateway_attributes__
psa_status_t tfm_psa_call_veneer(psa_handle_t handle,
                                 struct tfm_control_parameter_t *ctrl_param,
                                 const psa_invec *in_vec, psa_outvec *out_vec)
{
    VENEER_TO_SVC(TFM_SVC_PSA_CALL);
}

__tfm_psa_secure_gateway_attributes__
void tfm_psa_close_veneer(psa_handle_t handle)
{
    VENEER_TO_SVC(TFM_SVC_PSA_CLOSE);
}
