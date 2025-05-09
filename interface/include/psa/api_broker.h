/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __PSA_API_BROKER_H__
#define __PSA_API_BROKER_H__

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "client.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(TFM_HYBRID_PLATFORM_API_BROKER)

enum tfm_hybrid_plat_api_broker_pe_exec_t {
    TFM_HYBRID_PLATFORM_API_BROKER_LOCAL_NSPE = 0,
    TFM_HYBRID_PLATFORM_API_BROKER_REMOTE_NSPE = 1,
    TFM_HYBRID_PLATFORM_API_BROKER_TYPE_COUNT,

    _TFM_HYBRID_PLATFORM_API_BROKER_TYPE_MAX = UINT8_MAX,
};

/**
 * \brief Set the running Processing Element execution target
 *
 * \return Returns 0 when successful, -1 otherwise
 */
int32_t tfm_hybrid_plat_api_broker_set_exec_target(
    enum tfm_hybrid_plat_api_broker_pe_exec_t exec_target);

#else /* TFM_HYBRID_PLATFORM_API_BROKER */
/*
 * When the API broker is not required, substitute the PSA APIs offered by
 * the TZ or MBOX layers to the the standard names.
 */

#if defined(CONFIG_TFM_USE_TRUSTZONE)
#ifndef psa_framework_version
#define psa_framework_version psa_framework_version_tz
#endif
#ifndef psa_version
#define psa_version           psa_version_tz
#endif
#ifndef psa_connect
#define psa_connect           psa_connect_tz
#endif
#ifndef psa_call
#define psa_call              psa_call_tz
#endif
#ifndef psa_close
#define psa_close             psa_close_tz
#endif
#endif /* CONFIG_TFM_USE_TRUSTZONE */

#if defined(TFM_PARTITION_NS_AGENT_MAILBOX)
#ifndef psa_framework_version
#define psa_framework_version psa_framework_version_multicore
#endif
#ifndef psa_version
#define psa_version           psa_version_multicore
#endif
#ifndef psa_connect
#define psa_connect           psa_connect_multicore
#endif
#ifndef psa_call
#define psa_call              psa_call_multicore
#endif
#ifndef psa_close
#define psa_close             psa_close_multicore
#endif
#endif /* TFM_PARTITION_NS_AGENT_MAILBOX */

#endif /* TFM_HYBRID_PLATFORM_API_BROKER */

#ifdef __cplusplus
}
#endif

#endif /* __PSA_API_BROKER_H__ */
