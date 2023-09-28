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

    .extern arch_cross_call

/* Macro to construct cross call */
.macro CROSS_CALL_FUNC func psa_target_api
    .global \func
    .extern \psa_target_api
    .func \func, \func
    .type \func %function
\func:
    push   {r4, lr}
    ldr    r4, =\psa_target_api
    /*
     * R12 stores address of target api which will be called in
     * arch_cross_call.
     */
    mov    r12, r4
    bl     arch_cross_call
    pop    {r4, pc}
    .endfunc
    .endm

    CROSS_CALL_FUNC psa_framework_version_cross   tfm_spm_client_psa_framework_version
    CROSS_CALL_FUNC psa_version_cross             tfm_spm_client_psa_version
    CROSS_CALL_FUNC tfm_psa_call_pack_cross       tfm_spm_client_psa_call
    CROSS_CALL_FUNC psa_wait_cross                tfm_spm_partition_psa_wait
    CROSS_CALL_FUNC psa_get_cross                 tfm_spm_partition_psa_get
    CROSS_CALL_FUNC psa_read_cross                tfm_spm_partition_psa_read
    CROSS_CALL_FUNC psa_skip_cross                tfm_spm_partition_psa_skip
    CROSS_CALL_FUNC psa_write_cross               tfm_spm_partition_psa_write
    CROSS_CALL_FUNC psa_reply_cross               tfm_spm_partition_psa_reply
    CROSS_CALL_FUNC psa_panic_cross               tfm_spm_partition_psa_panic
    CROSS_CALL_FUNC psa_rot_lifecycle_state_cross tfm_spm_get_lifecycle_state

#if CONFIG_TFM_DOORBELL_API == 1
    CROSS_CALL_FUNC psa_notify_cross              tfm_spm_partition_psa_notify
    CROSS_CALL_FUNC psa_clear_cross               tfm_spm_partition_psa_clear
#endif  /* CONFIG_TFM_DOORBELL_API == 1 */

 /* Following PSA APIs are only needed by connection-based services */
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    CROSS_CALL_FUNC psa_connect_cross             tfm_spm_client_psa_connect
    CROSS_CALL_FUNC psa_close_cross               tfm_spm_client_psa_close
    CROSS_CALL_FUNC psa_set_rhandle_cross         tfm_spm_partition_psa_set_rhandle
#endif  /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */

#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
    CROSS_CALL_FUNC psa_irq_enable_cross          tfm_spm_partition_psa_irq_enable
    CROSS_CALL_FUNC psa_irq_disable_cross         tfm_spm_partition_psa_irq_disable

 /* This API is only used for FLIH. */
#if CONFIG_TFM_FLIH_API == 1
    CROSS_CALL_FUNC psa_reset_signal_cross        tfm_spm_partition_psa_reset_signal
#endif  /* CONFIG_TFM_FLIH_API == 1 */

 /* This API is only used for SLIH. */
#if CONFIG_TFM_SLIH_API == 1
    CROSS_CALL_FUNC psa_eoi_cross                 tfm_spm_partition_psa_eoi
#endif  /* CONFIG_TFM_SLIH_API */
#endif  /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */

#if PSA_FRAMEWORK_HAS_MM_IOVEC
    CROSS_CALL_FUNC psa_map_invec_cross           tfm_spm_partition_psa_map_invec
    CROSS_CALL_FUNC psa_unmap_invec_cross         tfm_spm_partition_psa_unmap_invec
    CROSS_CALL_FUNC psa_map_outvec_cross          tfm_spm_partition_psa_map_outvec
    CROSS_CALL_FUNC psa_unmap_outvec_cross        tfm_spm_partition_psa_unmap_outvec
#endif  /* PSA_FRAMEWORK_HAS_MM_IOVEC */

#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
    CROSS_CALL_FUNC agent_psa_call_cross          tfm_spm_agent_psa_call

#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    CROSS_CALL_FUNC agent_psa_connect_cross       tfm_spm_agent_psa_connect
#endif  /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif  /* TFM_PARTITION_NS_AGENT_MAILBOX */

    .end
