/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "config_spm.h"

    .syntax unified
    .section .psa_interface_cross_call
    .text
    .thumb
    .thumb_func
    .align  2

/*
 * R12 stores address of target api which will be called in
 * arch_cross_call.
 */
.macro CROSS_CALL_ENTRY    psa_target_api
    push   {r4, lr}
    ldr    r4, =\psa_target_api
    mov    r12, r4
    bl     arch_cross_call
    pop    {r4, pc}
    .endm

    .global psa_framework_version_cross
    .func psa_framework_version_cross, psa_framework_version_cross
    .type psa_framework_version_cross %function
psa_framework_version_cross:
    CROSS_CALL_ENTRY tfm_spm_client_psa_framework_version
    .endfunc

    .global psa_version_cross
    .func psa_version_cross, psa_version_cross
    .type psa_version_cross %function
psa_version_cross:
    CROSS_CALL_ENTRY tfm_spm_client_psa_version
    .endfunc

    .global tfm_psa_call_pack_cross
    .func tfm_psa_call_pack_cross, tfm_psa_call_pack_cross
    .type tfm_psa_call_pack_cross %function
tfm_psa_call_pack_cross:
    CROSS_CALL_ENTRY tfm_spm_client_psa_call
    .endfunc

    .global psa_wait_cross
    .func psa_wait_cross, psa_wait_cross
    .type psa_wait_cross %function
psa_wait_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_wait
    .endfunc

    .global psa_get_cross
    .func psa_get_cross, psa_get_cross
    .type psa_get_cross %function
psa_get_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_get
    .endfunc

    .global psa_read_cross
    .func psa_read_cross, psa_read_cross
    .type psa_read_cross %function
psa_read_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_read
    .endfunc

    .global psa_skip_cross
    .func psa_skip_cross, psa_skip_cross
    .type psa_skip_cross %function
psa_skip_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_skip
   .endfunc

    .global psa_write_cross
    .func psa_write_cross, psa_write_cross
    .type psa_write_cross %function
psa_write_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_write
    .endfunc

    .global psa_reply_cross
    .func psa_reply_cross, psa_reply_cross
    .type psa_reply_cross %function
psa_reply_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_reply
    .endfunc

#if CONFIG_TFM_DOORBELL_API == 1
    .global psa_notify_cross
    .func psa_notify_cross, psa_notify_cross
    .type psa_notify_cross %function
psa_notify_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_notify
    .endfunc

    .global psa_clear_cross
    .func psa_clear_cross, psa_clear_cross
    .type psa_clear_cross %function
psa_clear_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_clear
    .endfunc
#endif /* CONFIG_TFM_DOORBELL_API == 1 */

    .global psa_panic_cross
    .func psa_panic_cross, psa_panic_cross
    .type psa_panic_cross %function
psa_panic_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_panic
    .endfunc

    .global psa_rot_lifecycle_state_cross
    .func psa_rot_lifecycle_state_cross, psa_rot_lifecycle_state_cross
    .type psa_rot_lifecycle_state_cross %function
psa_rot_lifecycle_state_cross:
    CROSS_CALL_ENTRY tfm_spm_get_lifecycle_state
    .endfunc

#pragma message ("hehehe")

/* Following PSA APIs are only needed by connection-based services */
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1

#pragma message ("jfdklafjdaljfld")

    .global psa_connect_cross
    .func psa_connect_cross, psa_connect_cross
    .type psa_connect_cross %function
psa_connect_cross:
    CROSS_CALL_ENTRY tfm_spm_client_psa_connect
    .endfunc

    .global psa_close_cross
    .func psa_close_cross, psa_close_cross
    .type psa_close_cross %function
psa_close_cross:
    CROSS_CALL_ENTRY tfm_spm_client_psa_close
    .endfunc

    .global psa_set_rhandle_cross
    .func psa_set_rhandle_cross, psa_set_rhandle_cross
    .type psa_set_rhandle_cross %function
psa_set_rhandle_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_set_rhandle
    .endfunc
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */

#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
    .global psa_irq_enable_cross
    .func psa_irq_enable_cross, psa_irq_enable_cross
    .type psa_irq_enable_cross %function
psa_irq_enable_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_irq_enable
    .endfunc

    .global psa_irq_disable_cross
    .func psa_irq_disable_cross, psa_irq_disable_cross
    .type psa_irq_disable_cross %function
psa_irq_disable_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_irq_disable
    .endfunc

/* This API is only used for FLIH. */
#if CONFIG_TFM_FLIH_API == 1
    .global psa_reset_signal_cross
    .func psa_reset_signal_cross, psa_reset_signal_cross
    .type psa_reset_signal_cross %function
psa_reset_signal_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_reset_signal
    .endfunc
#endif /* CONFIG_TFM_FLIH_API == 1 */

/* This API is only used for SLIH. */
#if CONFIG_TFM_SLIH_API == 1
    .global psa_eoi_cross
    .func psa_eoi_cross, psa_eoi_cross
    .type psa_eoi_cross %function
psa_eoi_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_eoi
    .endfunc
#endif /* CONFIG_TFM_SLIH_API */
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */

#if PSA_FRAMEWORK_HAS_MM_IOVEC
    .global psa_map_invec_cross
    .func psa_map_invec_cross, psa_map_invec_cross
    .type psa_map_invec_cross %function
psa_map_invec_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_map_invec
    .endfunc

    .global psa_unmap_invec_cross
    .func psa_unmap_invec_cross, psa_unmap_invec_cross
    .type psa_unmap_invec_cross %function
psa_unmap_invec_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_unmap_invec
    .endfunc

    .global psa_map_outvec_cross
    .func psa_map_outvec_cross, psa_map_outvec_cross
    .type psa_map_outvec_cross %function
psa_map_outvec_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_map_outvec
    .endfunc

    .global psa_unmap_outvec_cross
    .func psa_unmap_outvec_cross, psa_unmap_outvec_cross
    .type psa_unmap_outvec_cross %function
psa_unmap_outvec_cross:
    CROSS_CALL_ENTRY tfm_spm_partition_psa_unmap_outvec
    .endfunc
#endif /* PSA_FRAMEWORK_HAS_MM_IOVEC */

#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
    .global agent_psa_call_cross
    .func agent_psa_call_cross, agent_psa_call_cross
    .type agent_psa_call_cross %function
agent_psa_call_cross:
    CROSS_CALL_ENTRY tfm_spm_agent_psa_call
    .endfunc

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    .global agent_psa_connect_cross
    .func agent_psa_connect_cross, agent_psa_connect_cross
    .type agent_psa_connect_cross %function
agent_psa_connect_cross:
    CROSS_CALL_ENTRY tfm_spm_agent_psa_connect
    .endfunc

#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif /* TFM_PARTITION_NS_AGENT_MAILBOX */

    .end
