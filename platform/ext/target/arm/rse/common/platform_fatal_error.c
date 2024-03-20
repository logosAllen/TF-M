/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "platform_fatal_error.h"

#ifdef RSE_FATAL_ERR_LOG_SECURITY_CONTROLS
static bool prevent_recursion = false;

void rse_platform_log_err(char *file, uint32_t line, uint32_t err, void *sp, bool is_fatal)
{
    enum lcm_tp_mode_t tp_mode = LCM_TP_MODE_PCI;
    enum lcm_lcs_t lcs = LCM_LCS_SE;
    enum lcm_bool_t sp_enabled = LCM_TRUE;

    /* Avoid issues where one of the following functions also throws a fatal
     * error.
     */
    if (prevent_recursion) {
        return;
    }

    if (lcm_get_tp_mode(&LCM_DEV_S, &tp_mode) != LCM_ERROR_NONE) {
        goto out;
    }
    if (lcm_get_lcs(&LCM_DEV_S, &lcs) != LCM_ERROR_NONE) {
        goto out;
    }
    if (lcm_get_sp_enabled(&LCM_DEV_S, &sp_enabled) != LCM_ERROR_NONE) {
        goto out;
    }

    if (tp_mode == LCM_TP_MODE_TCI || (lcs != LCM_LCS_SE && sp_enabled != LCM_TRUE)) {
        rse_subplatform_log_err(file, line, err, sp, is_fatal);
    }
out:
    prevent_recursion = false;
}

#else

void rse_platform_log_err(char *file, uint32_t line, uint32_t err, void *sp, bool is_fatal)
{
    rse_subplatform_log_err(file, line, err, sp, is_fatal);
}
#endif /* RSE_FATAL_ERR_LOG_SECURITY_CONTROLS */
