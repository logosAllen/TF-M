/*
 * Copyright (c) 2017-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "build_config_check.h"
#include "fih.h"
#include "platform_interface.h"
#include "svc_num.h"
#include "tfm_version.h"

static __attribute__ ((naked)) void spm_init(void)
{
    __ASM volatile("SVC %0           \n"
                   "BX LR            \n"
                   : : "I" (TFM_SVC_SPM_INIT));
}

int main(void)
{
    fih_int fih_rc = FIH_FAILURE;

    fih_delay_init();

    FIH_CALL(platform_init_system, fih_rc);
    if (fih_not_eq(fih_rc, fih_int_encode(TFM_SUCCESS))) {
        tfm_core_panic();
    }

    /* All isolation should have been set up at this point */
    FIH_LABEL_CRITICAL_POINT();

    /* Print the TF-M version */
    SPMLOG_INFMSG("\033[1;34mBooting TF-M "VERSION_FULLSTR"\033[0m\r\n");

    /* Move to handler mode for further SPM initialization. */
    spm_init();

    return 0;
}
