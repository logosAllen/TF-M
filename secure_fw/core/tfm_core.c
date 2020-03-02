/*
 * Copyright (c) 2017-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_config.h"
#include "tfm_internal.h"
#include "tfm_spm_hal.h"
#include "tfm_version.h"
#include "log/tfm_log.h"

int main(void)
{
    tfm_arch_init();
    tfm_core_validate_boot_data();

    if (tfm_platform_init() != TFM_PLAT_ERR_SUCCESS) {
        tfm_core_panic();
    }
    /* Print the TF-M version */
    LOG_MSG("\033[1;34mBooting TFM v%d.%d %s\033[0m\r\n",
            VERSION_MAJOR, VERSION_MINOR, VERSION_STRING);

    if (TFM_SPM_INIT(EXE_MODE, (uint32_t)tfm_spm_init) != SPM_ERR_OK) {
        tfm_core_panic();
    }
}
