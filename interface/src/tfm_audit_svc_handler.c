/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_ns_svc.h"
#include "tfm_audit_veneers.h"

/* SVC function implementations */
enum psa_audit_err tfm_audit_svc_retrieve_record(
                                const struct audit_core_retrieve_input *input_s,
                                    struct audit_core_retrieve_output *output_s)
{
    return tfm_audit_veneer_retrieve_record(input_s, output_s);
}

enum psa_audit_err tfm_audit_svc_get_info(uint32_t *num_records,
                                          uint32_t *size)
{
    return tfm_audit_veneer_get_info(num_records, size);
}

enum psa_audit_err tfm_audit_svc_get_record_info(const uint32_t record_index,
                                                 uint32_t *size)
{
    return tfm_audit_veneer_get_record_info(record_index, size);
}

enum psa_audit_err tfm_audit_svc_delete_record(const uint32_t record_index,
                                               const uint8_t *token,
                                               const uint32_t token_size)
{
    return tfm_audit_veneer_delete_record(record_index, token, token_size);
}
