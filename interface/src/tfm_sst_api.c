/*
 * Copyright (c) 2017-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "psa_protected_storage.h"

#include "tfm_ns_lock.h"
#include "tfm_sst_defs.h"
#include "tfm_veneers.h"

psa_ps_status_t psa_ps_set(psa_ps_uid_t uid,
                           uint32_t data_length,
                           const void *p_data,
                           psa_ps_create_flags_t create_flags)
{
    psa_status_t status;
    enum tfm_sst_err_t err;

    uint32_t in_len = 3;
    uint32_t out_len = 1;
    psa_invec  in_vec[in_len];
    psa_outvec out_vec[out_len];

    in_vec[0].base = &uid;
    in_vec[0].len  = sizeof(uid);
    in_vec[1].base = p_data;
    in_vec[1].len  = data_length;
    in_vec[2].base = &create_flags;
    in_vec[2].len  = sizeof(create_flags);

    out_vec[0].base = &err;
    out_vec[0].len  = sizeof(err);

    status = tfm_ns_lock_dispatch((veneer_fn)tfm_tfm_sst_set_req_veneer,
                                  (uint32_t)in_vec,  in_len,
                                  (uint32_t)out_vec, out_len);
    if (status != PSA_SUCCESS) {
        return PSA_PS_ERROR_OPERATION_FAILED;
    }

    return TFM_SST_PSA_RETURN(err);
}

psa_ps_status_t psa_ps_get(psa_ps_uid_t uid,
                           uint32_t data_offset,
                           uint32_t data_length,
                           void *p_data)
{
    psa_status_t status;
    enum tfm_sst_err_t err;

    uint32_t in_len = 2;
    uint32_t out_len = 2;
    psa_invec  in_vec[in_len];
    psa_outvec out_vec[out_len];

    in_vec[0].base = &uid;
    in_vec[0].len  = sizeof(uid);
    in_vec[1].base = &data_offset;
    in_vec[1].len  = sizeof(data_offset);

    out_vec[0].base = &err;
    out_vec[0].len  = sizeof(err);
    out_vec[1].base = p_data;
    out_vec[1].len  = data_length;

    status = tfm_ns_lock_dispatch((veneer_fn)tfm_tfm_sst_get_req_veneer,
                                  (uint32_t)in_vec,  in_len,
                                  (uint32_t)out_vec, out_len);

    if (status != PSA_SUCCESS) {
        return PSA_PS_ERROR_OPERATION_FAILED;
    }

    return TFM_SST_PSA_RETURN(err);
}

psa_ps_status_t psa_ps_get_info(psa_ps_uid_t uid, struct psa_ps_info_t *p_info)
{
    psa_status_t status;
    enum tfm_sst_err_t err;

    uint32_t in_len = 1;
    uint32_t out_len = 2;
    psa_invec  in_vec[in_len];
    psa_outvec out_vec[out_len];

    in_vec[0].base = &uid;
    in_vec[0].len  = sizeof(uid);

    out_vec[0].base = &err;
    out_vec[0].len  = sizeof(err);
    out_vec[1].base = p_info;
    out_vec[1].len  = sizeof(*p_info);

    status = tfm_ns_lock_dispatch((veneer_fn)tfm_tfm_sst_get_info_req_veneer,
                                  (uint32_t)in_vec,  in_len,
                                  (uint32_t)out_vec, out_len);

    if (status != PSA_SUCCESS) {
        return PSA_PS_ERROR_OPERATION_FAILED;
    }

    return TFM_SST_PSA_RETURN(err);
}

psa_ps_status_t psa_ps_remove(psa_ps_uid_t uid)
{
    psa_status_t status;
    enum tfm_sst_err_t err;

    uint32_t in_len = 1;
    uint32_t out_len = 1;
    psa_invec  in_vec[in_len];
    psa_outvec out_vec[out_len];

    in_vec[0].base = &uid;
    in_vec[0].len  = sizeof(uid);

    out_vec[0].base = &err;
    out_vec[0].len  = sizeof(err);

    status = tfm_ns_lock_dispatch((veneer_fn)tfm_tfm_sst_remove_req_veneer,
                                  (uint32_t)in_vec,  in_len,
                                  (uint32_t)out_vec, out_len);

    if (status != PSA_SUCCESS) {
        return PSA_PS_ERROR_OPERATION_FAILED;
    }

    return TFM_SST_PSA_RETURN(err);
}

psa_ps_status_t psa_ps_create(psa_ps_uid_t uid, uint32_t size,
                              psa_ps_create_flags_t create_flags)
{
    (void)uid, (void)size, (void)create_flags;
    return PSA_PS_ERROR_NOT_SUPPORTED;
}

psa_ps_status_t psa_ps_set_extended(psa_ps_uid_t uid, uint32_t data_offset,
                                    uint32_t data_length, const void *p_data)
{
    (void)uid, (void)data_offset, (void)data_length, (void)p_data;
    return PSA_PS_ERROR_NOT_SUPPORTED;
}

uint32_t psa_ps_get_support(void)
{
    /* Initialise support_flags to a sensible default, to avoid returning an
     * uninitialised value in case the secure function fails.
     */
    uint32_t support_flags = 0;
    uint32_t out_len = 1;
    psa_outvec  out_vec[out_len];

    out_vec[0].base = &support_flags;
    out_vec[0].len  = sizeof(support_flags);


    /* The PSA API does not return an error, so any error from TF-M is
     * ignored.
     */
    (void)tfm_ns_lock_dispatch((veneer_fn)tfm_tfm_sst_get_support_req_veneer,
                               (uint32_t)NULL,  0,
                               (uint32_t)out_vec, out_len);

    return support_flags;
}
