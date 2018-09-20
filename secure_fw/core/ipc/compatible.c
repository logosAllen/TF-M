/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include "psa_client.h"
#include "psa_service.h"
#include "tfm_svc.h"
#include "compatible.h"
#include "syscalls.h"

int32_t SVC_Handler_IPC(tfm_svc_number_t svc_num, uint32_t *ctx)
{
    switch (svc_num) {
    case TFM_SVC_PSA_FRAMEWORK_VERSION:
        return syscall_psa_framework_version();
    case TFM_SVC_PSA_VERSION:
        return syscall_psa_version(ctx, false);
    case TFM_SVC_PSA_CONNECT:
        return syscall_psa_connect(ctx, false);
    case TFM_SVC_PSA_CALL:
        syscall_psa_call(ctx, false);
        break;
    case TFM_SVC_PSA_CLOSE:
        syscall_psa_close(ctx, false);
        break;
    case TFM_SVC_PSA_WAIT_ANY:
        return syscall_psa_wait_any(ctx);
    case TFM_SVC_PSA_WAIT_INTERRUPT:
        return syscall_psa_wait_interrupt(ctx);
    case TFM_SVC_PSA_GET:
        syscall_psa_get(ctx);
        break;
    case TFM_SVC_PSA_IDENTITY:
        syscall_psa_identity(ctx);
        break;
    case TFM_SVC_PSA_SET_RHANDLE:
        syscall_psa_set_rhandle(ctx);
        break;
    case TFM_SVC_PSA_READ:
        return syscall_psa_read(ctx);
    case TFM_SVC_PSA_SKIP:
        return syscall_psa_skip(ctx);
    case TFM_SVC_PSA_WRITE:
        syscall_psa_write(ctx);
        break;
    case TFM_SVC_PSA_END:
        syscall_psa_end(ctx);
        break;
    case TFM_SVC_PSA_NOTIFY:
        syscall_psa_notify(ctx);
        break;
    case TFM_SVC_PSA_CLEAR:
        syscall_psa_clear(ctx);
        break;
    case TFM_SVC_PSA_EOI:
        syscall_psa_eoi(ctx);
        break;
    default:
        break;
    }
    return PSA_SUCCESS;
}
