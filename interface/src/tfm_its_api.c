/*
 * Copyright (c) 2019-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "psa/client.h"
#include "psa/internal_trusted_storage.h"
#include "psa_manifest/sid.h"
#include "tfm_api.h"
#include "tfm_its_defs.h"
#ifdef PLATFORM_HAS_PS_WITHOUT_ITS
#include "psa_manifest/pid.h"
#include "tfm_internal_trusted_storage.h"

uint8_t *p_psa_src_data;
uint8_t *p_psa_dest_data;
#endif /* PLATFORM_HAS_PS_WITHOUT_ITS */

psa_status_t psa_its_set(psa_storage_uid_t uid,
                         size_t data_length,
                         const void *p_data,
                         psa_storage_create_flags_t create_flags)
{
    psa_status_t status;

#ifdef PLATFORM_HAS_PS_WITHOUT_ITS
    p_psa_src_data = p_data;
    status = tfm_its_set(TFM_SP_PS, uid, data_length, create_flags);

#else
    psa_invec in_vec[] = {
        { .base = &uid, .len = sizeof(uid) },
        { .base = p_data, .len = data_length },
        { .base = &create_flags, .len = sizeof(create_flags) }
    };

    status = psa_call(TFM_INTERNAL_TRUSTED_STORAGE_SERVICE_HANDLE, TFM_ITS_SET,
                      in_vec, IOVEC_LEN(in_vec), NULL, 0);

#endif /* PLATFORM_HAS_PS_WITHOUT_ITS */

    return status;
}

psa_status_t psa_its_get(psa_storage_uid_t uid,
                         size_t data_offset,
                         size_t data_size,
                         void *p_data,
                         size_t *p_data_length)
{
    psa_status_t status;

#ifdef PLATFORM_HAS_PS_WITHOUT_ITS
    if (p_data_length == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    p_psa_dest_data = p_data;
    status = tfm_its_get(TFM_SP_PS, uid, data_offset, data_size, p_data_length);

#else
    psa_invec in_vec[] = {
        { .base = &uid, .len = sizeof(uid) },
        { .base = &data_offset, .len = sizeof(data_offset) }
    };

    psa_outvec out_vec[] = {
        { .base = p_data, .len = data_size }
    };

    if (p_data_length == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    status = psa_call(TFM_INTERNAL_TRUSTED_STORAGE_SERVICE_HANDLE, TFM_ITS_GET,
                      in_vec, IOVEC_LEN(in_vec), out_vec, IOVEC_LEN(out_vec));

    *p_data_length = out_vec[0].len;

#endif /* PLATFORM_HAS_PS_WITHOUT_ITS */

    return status;
}

psa_status_t psa_its_get_info(psa_storage_uid_t uid,
                              struct psa_storage_info_t *p_info)
{
    psa_status_t status;

#ifdef PLATFORM_HAS_PS_WITHOUT_ITS
    status = tfm_its_get_info(TFM_SP_PS, uid, p_info);
#else
    psa_invec in_vec[] = {
        { .base = &uid, .len = sizeof(uid) }
    };

    psa_outvec out_vec[] = {
        { .base = p_info, .len = sizeof(*p_info) }
    };

    status = psa_call(TFM_INTERNAL_TRUSTED_STORAGE_SERVICE_HANDLE,
                      TFM_ITS_GET_INFO, in_vec, IOVEC_LEN(in_vec), out_vec,
                      IOVEC_LEN(out_vec));

#endif /* PLATFORM_HAS_PS_WITHOUT_ITS */

    return status;
}

psa_status_t psa_its_remove(psa_storage_uid_t uid)
{
    psa_status_t status;

#ifdef PLATFORM_HAS_PS_WITHOUT_ITS
    status = tfm_its_remove(TFM_SP_PS, uid);
#else
    psa_invec in_vec[] = {
        { .base = &uid, .len = sizeof(uid) }
    };

    status = psa_call(TFM_INTERNAL_TRUSTED_STORAGE_SERVICE_HANDLE,
                      TFM_ITS_REMOVE, in_vec, IOVEC_LEN(in_vec), NULL, 0);

#endif /* PLATFORM_HAS_PS_WITHOUT_ITS */

    return status;
}
