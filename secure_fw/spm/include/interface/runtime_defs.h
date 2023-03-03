/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon
 * company) or an affiliate of Cypress Semiconductor Corporation. All rights
 * reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RUNTIME_DEFS_H__
#define __RUNTIME_DEFS_H__

#include <stdint.h>

#include "psa/client.h"
#include "psa/error.h"
#include "psa/service.h"

/* SFN defs */
typedef psa_status_t (*service_fn_t)(psa_msg_t *msg);
typedef psa_status_t (*sfn_init_fn_t)(void *param);

/* PSA API dispatcher for IPC model. */
#if CONFIG_TFM_SPM_BACKEND_IPC == 1

typedef psa_status_t     (*psa_call_fn_t)(psa_handle_t, uint32_t,
                                          const psa_invec *in_vec,
                                          psa_outvec *out_vec);
typedef psa_handle_t     (*psa_connect_fn_t)(uint32_t, uint32_t);
typedef void             (*psa_close_fn_t)(psa_handle_t);
typedef uint32_t         (*psa_version_fn_t)(uint32_t);
typedef uint32_t         (*psa_framework_version_fn_t)(void);
typedef psa_signal_t     (*psa_wait_fn_t)(psa_signal_t signal_mask,
                                          uint32_t timeout);
typedef psa_status_t     (*psa_get_fn_t)(psa_signal_t signal, psa_msg_t *msg);
typedef size_t           (*psa_read_fn_t)(psa_handle_t msg_handle,
                                          uint32_t invec_idx,
                                          void *buffer,
                                          size_t num_bytes);
typedef size_t           (*psa_skip_fn_t)(psa_handle_t msg_handle,
                                          uint32_t invec_idx,
                                          size_t num_bytes);
typedef void             (*psa_write_fn_t)(psa_handle_t msg_handle,
                                           uint32_t outvec_idx,
                                           const void *buffer,
                                           size_t num_bytes);
typedef void             (*psa_reply_fn_t)(psa_handle_t msg_handle,
                                           psa_status_t retval);
typedef void             (*psa_notify_fn_t)(int32_t partition_id);
typedef void             (*psa_clear_fn_t)(void);
typedef void             (*psa_panic_fn_t)(void);
typedef uint32_t         (*psa_rot_lifecycle_state_fn_t)(void);
typedef void             (*psa_set_rhandle_fn_t)(psa_handle_t msg_handle,
                                                 void *rhandle);
typedef void             (*psa_irq_enable_fn_t)(psa_signal_t irq_signal);
typedef psa_irq_status_t (*psa_irq_disable_fn_t)(psa_signal_t irq_signal);
typedef void             (*psa_reset_signal_fn_t)(psa_signal_t irq_signal);
typedef void             (*psa_eoi_fn_t)(psa_signal_t irq_signal);
typedef void *           (*psa_map_invec_fn_t)(psa_handle_t msg_handle,
                                               uint32_t invec_idx);
typedef void             (*psa_unmap_invec_fn_t)(psa_handle_t msg_handle,
                                                 uint32_t invec_idx);
typedef void *           (*psa_map_outvec_fn_t)(psa_handle_t msg_handle,
                                                uint32_t outvec_idx);
typedef void             (*psa_unmap_outvec_fn_t)(psa_handle_t msg_handle,
                                                  uint32_t outvec_idx,
                                                  size_t len);

struct psa_api_tbl_t {
    psa_call_fn_t                   psa_call;
    psa_version_fn_t                psa_version;
    psa_framework_version_fn_t      psa_framework_version;
    psa_wait_fn_t                   psa_wait;
    psa_get_fn_t                    psa_get;
    psa_read_fn_t                   psa_read;
    psa_skip_fn_t                   psa_skip;
    psa_write_fn_t                  psa_write;
    psa_reply_fn_t                  psa_reply;
    psa_panic_fn_t                  psa_panic;
    psa_rot_lifecycle_state_fn_t    psa_rot_lifecycle_state;
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    psa_connect_fn_t                psa_connect;
    psa_close_fn_t                  psa_close;
    psa_set_rhandle_fn_t            psa_set_rhandle;
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#if CONFIG_TFM_DOORBELL_API == 1
    psa_notify_fn_t                 psa_notify;
    psa_clear_fn_t                  psa_clear;
#endif /* CONFIG_TFM_DOORBELL_API == 1 */
#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
    psa_irq_enable_fn_t             psa_irq_enable;
    psa_irq_disable_fn_t            psa_irq_disable;
#if CONFIG_TFM_FLIH_API == 1
    psa_reset_signal_fn_t           psa_reset_signal;
#endif /* CONFIG_TFM_FLIH_API == 1 */
#if CONFIG_TFM_SLIH_API == 1
    psa_eoi_fn_t                    psa_eoi;
#endif /* CONFIG_TFM_SLIH_API == 1 */
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */
#if PSA_FRAMEWORK_HAS_MM_IOVEC
    psa_map_invec_fn_t              psa_map_invec;
    psa_unmap_invec_fn_t            psa_unmap_invec;
    psa_map_outvec_fn_t             psa_map_outvec;
    psa_unmap_outvec_fn_t           psa_unmap_outvec;
#endif /* PSA_FRAMEWORK_HAS_MM_IOVEC */
};

struct runtime_metadata_t {
    uintptr_t            entry;      /* Entry function */
    struct psa_api_tbl_t *psa_fns;   /* PSA API entry table */
    uint32_t             n_sfn;      /* Number of Secure FuNctions */
    service_fn_t         sfn_table[];/* Secure FuNctions Table */
};
#endif /* CONFIG_TFM_SPM_BACKEND_IPC == 1 */

#endif /* __RUNTIME_DEFS_H__ */
