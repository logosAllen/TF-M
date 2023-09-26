/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "svc_num.h"

    .syntax unified
    .section TFM_UNPRIV_CODE
    .text
    .thumb
    .thumb_func
    .align  2

    .global tfm_core_get_boot_data
    .func tfm_core_get_boot_data, tfm_core_get_boot_data
    .type tfm_core_get_boot_data %function
tfm_core_get_boot_data:
    SVC      TFM_SVC_GET_BOOT_DATA
    BX       lr
    .endfunc

#if TFM_ISOLATION_LEVEL != 1
/* Entry point when Partition FLIH functions return */
    .global tfm_flih_func_return
    .func tfm_flih_func_return, tfm_flih_func_return
    .type tfm_flih_func_return %function
tfm_flih_func_return:
    SVC      TFM_SVC_FLIH_FUNC_RETURN
    BX       lr
    .endfunc
#endif /* TFM_ISOLATION_LEVEL != 1 */

    .end
