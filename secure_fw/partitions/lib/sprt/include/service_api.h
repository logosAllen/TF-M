/*
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __SERVICE_API_H__
#define __SERVICE_API_H__

#include <stdint.h>
#include "tfm_boot_status.h"

/**
 * \brief Retrieve secure partition related data from shared memory area, which
 *        stores shared data between bootloader and runtime firmware.
 *
 * \param[in]  major_type  Major type.
 * \param[out] boot_data   Pointer to boot data.
 * \param[in]  len         The length of the boot data.
 */
int32_t tfm_core_get_boot_data(uint8_t major_type,
                               struct tfm_boot_data *boot_data,
                               uint32_t len);

/**
 * \brief Retrieve secure partition related TLV entry types from shared memory
 *        area, which stores shared data between bootloader and runtime
 *        firmware.
 *
 * \param[in]  major_type  Major type.
 * \param[out] list        The list to receive TLV entry types.
 * \param[in]  size        The size of the list.
 */
int32_t tfm_core_get_boot_entry_type(uint8_t major_type,
                                     struct tfm_boot_tlv_type_list *list,
                                     size_t size);

/**
 * \brief Retrieve the data of a single TLV entry specified by the specific TLV
 *        type from shared memory area, which stores shared data between
 *        bootloader and runtime firmware.
 *
 * \param[in]  tlv_type    Major type.
 * \param[out] entry       The buffer to receive the TLV entry data.
 * \param[in]  size        The size of the buffer.
 */
int32_t tfm_core_get_boot_entry_data(uint16_t tlv_type,
                                     struct tfm_boot_tlv_entry_data *entry,
                                     size_t size);

#endif /* __SERVICE_API_H__ */
