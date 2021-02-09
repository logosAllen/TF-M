/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "psa/service.h"
#include "spm_partition_defs.h"
#include "svc_num.h"

__attribute__((naked))
static void tfm_flih_return(psa_flih_result_t result,
                            psa_signal_t signal,
                            uint32_t pid) {
    __ASM volatile("SVC %0           \n"
                   "BX  r0           \n"
                   : : "I" (TFM_SVC_FLIH_RETURN));
}

/* De-privileged execution */
void tfm_flih_wrapper(psa_flih_func flih_func, psa_signal_t signal,
                      uint32_t pid) {
    psa_flih_result_t result;

    if (!flih_func) {
        psa_panic();
    }

    result = flih_func();
    if (result != PSA_FLIH_NO_SIGNAL && result != PSA_FLIH_SIGNAL) {
        psa_panic();
    }

    tfm_flih_return(result, signal, pid);
}
