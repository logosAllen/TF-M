/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __PSA_INTERFACE_REDIRECT_H__
#define __PSA_INTERFACE_REDIRECT_H__

#if defined(CONFIG_TFM_PSA_API_SUPERVISOR_CALL)

#define psa_framework_version    psa_framework_version_svc
#define psa_version              psa_version_svc
#define psa_connect              psa_connect_svc
#define tfm_psa_call_pack        tfm_psa_call_pack_svc
#define psa_close                psa_close_svc
#define psa_wait                 psa_wait_svc
#define psa_get                  psa_get_svc
#define psa_set_rhandle          psa_set_rhandle_svc
#define psa_read                 psa_read_svc
#define psa_skip                 psa_skip_svc
#define psa_write                psa_write_svc
#define psa_reply                psa_reply_svc
#define psa_notify               psa_notify_svc
#define psa_clear                psa_clear_svc
#define psa_eoi                  psa_eoi_svc
#define psa_panic                psa_panic_svc
#define psa_irq_enable           psa_irq_enable_svc
#define psa_irq_disable          psa_irq_disable_svc
#define psa_reset_signal         psa_reset_signal_svc
#define psa_rot_lifecycle_state  psa_rot_lifecycle_state_svc

#elif defined(CONFIG_TFM_PSA_API_STACK_SWITCH_CALL)

#define psa_framework_version    psa_framework_version_spcall
#define psa_version              psa_version_spcall
#define psa_connect              psa_connect_spcall
#define tfm_psa_call_pack        tfm_psa_call_pack_spcall
#define psa_close                psa_close_spcall
#define psa_wait                 psa_wait_spcall
#define psa_get                  psa_get_spcall
#define psa_set_rhandle          psa_set_rhandle_spcall
#define psa_read                 psa_read_spcall
#define psa_skip                 psa_skip_spcall
#define psa_write                psa_write_spcall
#define psa_reply                psa_reply_spcall
#define psa_notify               psa_notify_spcall
#define psa_clear                psa_clear_spcall
#define psa_eoi                  psa_eoi_spcall
#define psa_panic                psa_panic_spcall
#define psa_irq_enable           psa_irq_enable_spcall
#define psa_irq_disable          psa_irq_disable_spcall
#define psa_reset_signal         psa_reset_signal_spcall
#define psa_rot_lifecycle_state  psa_rot_lifecycle_state_spcall

#elif defined(CONFIG_TFM_PSA_API_DIRECT_CALL)

#define psa_framework_version    tfm_spm_client_psa_framework_version
#define psa_version              tfm_spm_client_psa_version
#define psa_connect              psa_connect_direct
#define tfm_psa_call_pack        tfm_psa_call_pack_direct
#define psa_close                psa_close_direct
#define psa_wait                 tfm_spm_partition_psa_wait
#define psa_read                 tfm_spm_partition_psa_read
#define psa_skip                 tfm_spm_partition_psa_skip
#define psa_write                tfm_spm_partition_psa_write

#else

#error "NO ABI is chosen, check configurations."

#endif

#endif /* __PSA_INTERFACE_REDIRECT_H__ */
