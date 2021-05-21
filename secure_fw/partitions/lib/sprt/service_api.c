/*
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis_compiler.h"
#include "service_api.h"
#ifdef TFM_PSA_API
#include "svc_num.h"
#else
#include "tfm_core_svc.h"
#endif /* TFM_PSA_API */

#ifdef BOOT_DATA_SINGLE_ENTRY_READ
__attribute__((naked))
int32_t tfm_core_get_boot_entry_type(uint8_t major_type,
                                     struct tfm_boot_tlv_type_list *list,
                                     size_t size)
{
    __ASM volatile(
        "SVC    %0\n"
        "BX     lr\n"
        : : "I" (TFM_SVC_GET_BOOT_ENTRY_TYPE));
}

__attribute__((naked))
int32_t tfm_core_get_boot_entry_data(uint16_t tlv_type,
                                     struct tfm_boot_tlv_entry_data *entry,
                                     size_t size)
{
    __ASM volatile(
        "SVC    %0\n"
        "BX     lr\n"
        : : "I" (TFM_SVC_GET_BOOT_ENTRY_DATA));
}
#else /* BOOT_DATA_SINGLE_ENTRY_READ */
__attribute__((naked))
int32_t tfm_core_get_boot_data(uint8_t major_type,
                               struct tfm_boot_data *boot_status,
                               uint32_t len)
{
    __ASM volatile(
        "SVC    %0\n"
        "BX     lr\n"
        : : "I" (TFM_SVC_GET_BOOT_DATA));
}
#endif /* BOOT_DATA_SINGLE_ENTRY_READ */
