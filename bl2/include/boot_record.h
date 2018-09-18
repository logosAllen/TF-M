/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BOOT_RECORD_H__
#define __BOOT_RECORD_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Add a data item to the shared data area between bootloader and
 *        runtime SW
 *
 * \param[in] major_type  TLV major type, identify consumer
 * \param[in] minor_type  TLV minor type, identify TLV type
 * \param[in] size        length of added data
 * \param[in] data        pointer to data
 *
 * \return Returns 0 if no error occurred, otherwise 1.
 */
uint32_t boot_add_data_to_shared_area(uint8_t        major_type,
                                      uint8_t        minor_type,
                                      size_t         size,
                                      const uint8_t *data);

#ifdef __cplusplus
}
#endif

#endif /* __BOOT_RECORD_H__ */
