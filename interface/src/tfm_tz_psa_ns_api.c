/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifdef TFM_HYBRID_PLATFORM_API_BROKER
#include "psa/api_broker.h"
#endif
#include "psa/client.h"
#include "tfm_ns_interface.h"
#include "tfm_psa_call_pack.h"

/*
 **** API functions for TrustZone Interface ****
 *
 * The "tz" client API is renamed to standard API naming convention by the
 * api_broker header file.
 *
 * Simply put, if no API broker is required, <psa_function>_tz becomes <psa_function>
 *
 * The client always calls the APIs with the standard names.
 */

#if CONFIG_TFM_REENTRANCY_CHECK == 1
enum tfm_reenter_check_err_t tfm_ns_check_safe_entry(void)
{
    return tfm_ns_interface_dispatch(
        (veneer_fn)tfm_ns_check_safe_entry_veneer, 0, 0, 0, 0);
}

enum tfm_reenter_check_err_t tfm_ns_check_exit(void)
{
    return tfm_ns_interface_dispatch(
        (veneer_fn)tfm_ns_check_exit_veneer, 0, 0, 0, 0);
}
#else
/*
 * NS client can only use the reenter protection flag mechanism when its
 * implementation is available in TF-M. If not, return an error by default.
 */
enum tfm_reenter_check_err_t tfm_ns_check_safe_entry(void)
{
    return TFM_REENTRANCY_CHECK_ERR_FLAG_STATUS;
}

enum tfm_reenter_check_err_t tfm_ns_check_exit(void)
{
    return TFM_REENTRANCY_CHECK_ERR_FLAG_STATUS;
}
#endif

uint32_t psa_framework_version_tz(void)
{
    return tfm_ns_interface_dispatch(
                                (veneer_fn)tfm_psa_framework_version_veneer,
                                0,
                                0,
                                0,
                                0);
}

uint32_t psa_version_tz(uint32_t sid)
{
    return tfm_ns_interface_dispatch(
                                (veneer_fn)tfm_psa_version_veneer,
                                sid,
                                0,
                                0,
                                0);
}

psa_status_t psa_call_tz(psa_handle_t handle, int32_t type,
                      const psa_invec *in_vec,
                      size_t in_len,
                      psa_outvec *out_vec,
                      size_t out_len)
{
    if ((type    > PSA_CALL_TYPE_MAX) ||
        (type    < PSA_CALL_TYPE_MIN) ||
        (in_len  > PSA_MAX_IOVEC)     ||
        (out_len > PSA_MAX_IOVEC)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    return tfm_ns_interface_dispatch(
                                (veneer_fn)tfm_psa_call_veneer,
                                (uint32_t)handle,
                                PARAM_PACK(type, in_len, out_len),
                                (uint32_t)in_vec,
                                (uint32_t)out_vec);
}

psa_handle_t psa_connect_tz(uint32_t sid, uint32_t version)
{
    return tfm_ns_interface_dispatch((veneer_fn)tfm_psa_connect_veneer, sid, version, 0, 0);
}

void psa_close_tz(psa_handle_t handle)
{
    (void)tfm_ns_interface_dispatch((veneer_fn)tfm_psa_close_veneer, (uint32_t)handle, 0, 0, 0);
}
