/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "compiler_ext_defs.h"
#include "config_spm.h"
#include "ffm/psa_api.h"
#include "spm.h"
#include "svc_num.h"
#include "tfm_psa_call_pack.h"
#include "psa/client.h"
#include "psa/lifecycle.h"
#include "psa/service.h"
#include "runtime_defs.h"
#include "tfm_arch.h"

extern uint32_t psa_framework_version_cross(void);
extern uint32_t psa_version_cross(uint32_t sid);
extern psa_status_t tfm_psa_call_pack_cross(psa_handle_t handle,
                                            uint32_t ctrl_param,
                                            const psa_invec *in_vec,
                                            psa_outvec *out_vec);

extern psa_signal_t psa_wait_cross(psa_signal_t signal_mask, uint32_t timeout);
extern psa_status_t psa_get_cross(psa_signal_t signal, psa_msg_t *msg);
extern size_t psa_read_cross(psa_handle_t msg_handle, uint32_t invec_idx,
                             void *buffer, size_t num_bytes);
extern size_t psa_skip_cross(psa_handle_t msg_handle,
                             uint32_t invec_idx, size_t num_bytes);
extern void psa_write_cross(psa_handle_t msg_handle, uint32_t outvec_idx,
                            const void *buffer, size_t num_bytes);
extern void psa_reply_cross(psa_handle_t msg_handle, psa_status_t status);
extern void psa_panic_cross(void);
extern uint32_t psa_rot_lifecycle_state_cross(void);

#if CONFIG_TFM_DOORBELL_API == 1
extern void psa_notify_cross(int32_t partition_id);
extern void psa_clear_cross(void);
#endif /* CONFIG_TFM_DOORBELL_API == 1 */

/* Following PSA APIs are only needed by connection-based services */
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
extern psa_handle_t psa_connect_cross(uint32_t sid, uint32_t version);
extern void psa_close_cross(psa_handle_t handle);
extern void psa_set_rhandle_cross(psa_handle_t msg_handle, void *rhandle);
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */

#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
extern void psa_irq_enable_cross(psa_signal_t irq_signal);
extern psa_irq_status_t psa_irq_disable_cross(psa_signal_t irq_signal);

/* This API is only used for FLIH. */
#if CONFIG_TFM_FLIH_API == 1
extern void psa_reset_signal_cross(psa_signal_t irq_signal);
#endif /* CONFIG_TFM_FLIH_API == 1 */

/* This API is only used for SLIH. */
#if CONFIG_TFM_SLIH_API == 1
extern void psa_eoi_cross(psa_signal_t irq_signal);
#endif /* CONFIG_TFM_SLIH_API */
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */

#if PSA_FRAMEWORK_HAS_MM_IOVEC
extern const void *psa_map_invec_cross(psa_handle_t msg_handle, uint32_t invec_idx);
extern void psa_unmap_invec_cross(psa_handle_t msg_handle, uint32_t invec_idx);
extern void *psa_map_outvec_cross(psa_handle_t msg_handle, uint32_t outvec_idx);
extern void psa_unmap_outvec_cross(psa_handle_t msg_handle, uint32_t outvec_idx, size_t len);
#endif /* PSA_FRAMEWORK_HAS_MM_IOVEC */

#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
extern psa_status_t agent_psa_call_cross(psa_handle_t handle,
                                         uint32_t ctrl_param,
                                         const struct client_vectors *vecs,
                                         const struct client_params *params);
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
extern psa_handle_t agent_psa_connect_cross(uint32_t sid, uint32_t version,
                                            const struct client_params *params);
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif /* TFM_PARTITION_NS_AGENT_MAILBOX */

const struct psa_api_tbl_t psa_api_cross = {
                                tfm_psa_call_pack_cross,
                                psa_version_cross,
                                psa_framework_version_cross,
                                psa_wait_cross,
                                psa_get_cross,
                                psa_read_cross,
                                psa_skip_cross,
                                psa_write_cross,
                                psa_reply_cross,
                                psa_panic_cross,
                                psa_rot_lifecycle_state_cross,
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
                                psa_connect_cross,
                                psa_close_cross,
                                psa_set_rhandle_cross,
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API */
#if CONFIG_TFM_DOORBELL_API == 1
                                psa_notify_cross,
                                psa_clear_cross,
#endif /* CONFIG_TFM_DOORBELL_API == 1 */
#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
                                psa_irq_enable_cross,
                                psa_irq_disable_cross,
#if CONFIG_TFM_FLIH_API == 1
                                psa_reset_signal_cross,
#endif /* CONFIG_TFM_FLIH_API == 1 */
#if CONFIG_TFM_SLIH_API == 1
                                psa_eoi_cross,
#endif /* CONFIG_TFM_SLIH_API == 1 */
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */
#if PSA_FRAMEWORK_HAS_MM_IOVEC
                                psa_map_invec_cross,
                                psa_unmap_invec_cross,
                                psa_map_outvec_cross,
                                psa_unmap_outvec_cross,
#endif /* PSA_FRAMEWORK_HAS_MM_IOVEC */
#ifdef TFM_PARTITION_NS_AGENT_MAILBOX
                                agent_psa_call_cross,
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
                                agent_psa_connect_cross,
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
#endif /* TFM_PARTITION_NS_AGENT_MAILBOX */
                            };
