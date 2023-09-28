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

.macro .global func svc_id
    .global \func
    .func \func, \func
    .type \func  .global
\func:
    svc\svc_id
    bx     lr
    .endfunc
    .endm

    .global psa_framework_version_svc
    .func psa_framework_version_svc, psa_framework_version_svc
    .type psa_framework_version_svc  %function
psa_framework_version_svc:
    svc    TFM_SVC_PSA_FRAMEWORK_VERSION
    bx     lr
    .endfunc

    .global psa_version_svc
    .func psa_version_svc, psa_version_svc
    .type psa_version_svc  %function
psa_version_svc:
    svc    TFM_SVC_PSA_VERSION
    bx     lr
    .endfunc

    .global tfm_psa_call_pack_svc
    .func tfm_psa_call_pack_svc, tfm_psa_call_pack_svc
    .type tfm_psa_call_pack_svc  %function
tfm_psa_call_pack_svc:
    svc    TFM_SVC_PSA_CALL
    bx     lr
    .endfunc

    .global psa_wait_svc
    .func psa_wait_svc, psa_wait_svc
    .type psa_wait_svc  %function
psa_wait_svc:
    svc    TFM_SVC_PSA_WAIT
    bx     lr
    .endfunc

    .global psa_get_svc
    .func psa_get_svc, psa_get_svc
    .type psa_get_svc  %function
psa_get_svc:
    svc    TFM_SVC_PSA_GET
    bx     lr
    .endfunc

    .global psa_read_svc
    .func psa_read_svc, psa_get_svc
    .type psa_read_svc  %function
psa_read_svc:
    svc    TFM_SVC_PSA_READ
    bx     lr
    .endfunc

    .global psa_skip_svc
    .func psa_skip_svc, psa_skip_svc
    .type psa_skip_svc  %function
psa_skip_svc:
    svc    TFM_SVC_PSA_SKIP
    bx     lr
    .endfunc

    .global psa_write_svc
    .func psa_write_svc, psa_write_svc
    .type psa_write_svc  %function
psa_write_svc:
    svc    TFM_SVC_PSA_WRITE
    bx     lr
    .endfunc

    .global psa_reply_svc
    .func psa_reply_svc, psa_reply_svc
    .type psa_reply_svc  %function
psa_reply_svc:
    svc    TFM_SVC_PSA_REPLY
    bx     lr
    .endfunc

    .global psa_panic_svc
    .func psa_panic_svc, psa_panic_svc
    .type psa_panic_svc  %function
psa_panic_svc:
    svc    TFM_SVC_PSA_PANIC
    bx     lr
    .endfunc

    .global psa_rot_lifecycle_state_svc
    .func psa_rot_lifecycle_state_svc, psa_rot_lifecycle_state_svc
    .type psa_rot_lifecycle_state_svc  %function
psa_rot_lifecycle_state_svc:
    svc    TFM_SVC_PSA_LIFECYCLE
    bx     lr
    .endfunc

#if CONFIG_TFM_DOORBELL_API == 1
    .global psa_notify_svc
    .func psa_notify_svc, psa_notify_svc
    .type psa_notify_svc  %function
psa_notify_svc:
    svc    TFM_SVC_PSA_NOTIFY
    bx     lr
    .endfunc

    .global psa_clear_svc
    .func psa_clear_svc, psa_clear_svc
    .type psa_clear_svc  %function
psa_clear_svc:
    svc    TFM_SVC_PSA_CLEAR
    bx     lr
    .endfunc
#endif /* CONFIG_TFM_DOORBELL_API == 1 */

/* Following PSA APIs are only needed by connection-based services */
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    .global psa_connect_svc
    .func psa_connect_svc, psa_connect_svc
    .type psa_connect_svc  %function
psa_connect_svc:
    svc    TFM_SVC_PSA_CONNECT
    bx     lr
    .endfunc

    .global psa_close_svc
    .func psa_close_svc, psa_close_svc
    .type psa_close_svc  %function
psa_close_svc:
    svc    TFM_SVC_PSA_CLOSE
    bx     lr
    .endfunc

    .global psa_set_rhandle_svc
    .func psa_set_rhandle_svc, psa_set_rhandle_svc
    .type psa_set_rhandle_svc  %function
psa_set_rhandle_svc:
    svc    TFM_SVC_PSA_SET_RHANDLE
    bx     lr
    .endfunc
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */

#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
    .global psa_irq_enable_svc
    .func psa_irq_enable_svc, psa_irq_enable_svc
    .type psa_irq_enable_svc  %function
psa_irq_enable_svc:
    svc    TFM_SVC_PSA_IRQ_ENABLE
    bx     lr
    .endfunc

    .global psa_irq_disable_svc
    .func psa_irq_disable_svc, psa_irq_disable_svc
    .type psa_irq_disable_svc  %function
psa_irq_disable_svc:
    svc    TFM_SVC_PSA_IRQ_DISABLE
    bx     lr
    .endfunc

/* This API is only used for FLIH. */
#if CONFIG_TFM_FLIH_API == 1
    .global psa_reset_signal_svc
    .func psa_reset_signal_svc, psa_reset_signal_svc
    .type psa_reset_signal_svc  %function
psa_reset_signal_svc:
    svc    TFM_SVC_PSA_RESET_SIGNAL
    bx     lr
    .endfunc
#endif

/* This API is only used for SLIH. */
#if CONFIG_TFM_SLIH_API == 1
    .global psa_eoi_svc
    .func psa_eoi_svc, psa_eoi_svc
    .type psa_eoi_svc  %function
psa_eoi_svc:
    svc    TFM_SVC_PSA_EOI
    bx     lr
    .endfunc
#endif
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */

#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
    .global agent_psa_call_svc
    .func agent_psa_call_svc, agent_psa_call_svc
    .type agent_psa_call_svc  %function
agent_psa_call_svc:
    svc    TFM_SVC_AGENT_PSA_CALL
    bx     lr
    .endfunc

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    .global agent_psa_connect_svc
    .func agent_psa_connect_svc, agent_psa_connect_svc
    .type agent_psa_connect_svc  %function
agent_psa_connect_svc:
    svc    TFM_SVC_AGENT_PSA_CONNECT
    bx     lr
    .endfunc
#endif ;/* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif ;/* TFM_PARTITION_NS_AGENT_MAILBOX */

    .end
