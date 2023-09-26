/*
 * Copyright (c) 2023 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "config_spm.h"
#include "svc_num.h"

    .syntax unified
    .text
    .thumb
    .thumb_func
    .align  2

.macro SVCALL_FUNC func svc_id
    .global \func
    .func \func, \func
    .type \func  %function
\func:
    svc    \svc_id
    bx     lr
    .endfunc
    .endm

    SVCALL_FUNC psa_framework_version_svc       TFM_SVC_PSA_FRAMEWORK_VERSION
    SVCALL_FUNC psa_version_svc                 TFM_SVC_PSA_VERSION
    SVCALL_FUNC tfm_psa_call_pack_svc           TFM_SVC_PSA_CALL
    SVCALL_FUNC psa_wait_svc                    TFM_SVC_PSA_WAIT
    SVCALL_FUNC psa_get_svc                     TFM_SVC_PSA_GET
    SVCALL_FUNC psa_read_svc                    TFM_SVC_PSA_READ
    SVCALL_FUNC psa_skip_svc                    TFM_SVC_PSA_SKIP
    SVCALL_FUNC psa_write_svc                   TFM_SVC_PSA_WRITE
    SVCALL_FUNC psa_reply_svc                   TFM_SVC_PSA_REPLY
    SVCALL_FUNC psa_panic_svc                   TFM_SVC_PSA_PANIC
    SVCALL_FUNC psa_rot_lifecycle_state_svc     TFM_SVC_PSA_LIFECYCLE

#if CONFIG_TFM_DOORBELL_API == 1
    SVCALL_FUNC psa_notify_svc                  TFM_SVC_PSA_NOTIFY
    SVCALL_FUNC psa_clear_svc                   TFM_SVC_PSA_CLEAR
#endif /* CONFIG_TFM_DOORBELL_API == 1 */

/* Following PSA APIs are only needed by connection-based services */
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
   SVCALL_FUNC psa_connect_svc                 TFM_SVC_PSA_CONNECT
   SVCALL_FUNC psa_close_svc                   TFM_SVC_PSA_CLOSE
   SVCALL_FUNC psa_set_rhandle_svc             TFM_SVC_PSA_SET_RHANDLE
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */

#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
   SVCALL_FUNC psa_irq_enable_svc              TFM_SVC_PSA_IRQ_ENABLE
   SVCALL_FUNC psa_irq_disable_svc             TFM_SVC_PSA_IRQ_DISABLE

/* This API is only used for FLIH. */
#if CONFIG_TFM_FLIH_API == 1
   SVCALL_FUNC psa_reset_signal_svc            TFM_SVC_PSA_RESET_SIGNAL
#endif

/* This API is only used for SLIH. */
#if CONFIG_TFM_SLIH_API == 1
   SVCALL_FUNC psa_eoi_svc                     TFM_SVC_PSA_EOI
#endif
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */

#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
   SVCALL_FUNC agent_psa_call_svc              TFM_SVC_AGENT_PSA_CALL
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
   SVCALL_FUNC agent_psa_connect_svc           TFM_SVC_AGENT_PSA_CONNECT
#endif ;/* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif ;/* TFM_PARTITION_NS_AGENT_MAILBOX */

    .end
