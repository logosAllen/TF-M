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

    .global tfm_hal_output_sp_log
    .func tfm_hal_output_sp_log, tfm_hal_output_sp_log
    .type tfm_hal_output_sp_log %function
tfm_hal_output_sp_log:
    PUSH     {r7, lr}
    SUB      sp, sp, #8
    ADD      r7, sp, #0
    STR      r0, [r7, #4]
    STR      r1, [r7, #0]
    SVC      TFM_SVC_OUTPUT_UNPRIV_STRING
    ADDS     r7, r7, #8
    MOV      sp, r7
    POP      {r7, pc}
    .endfunc

    .end
