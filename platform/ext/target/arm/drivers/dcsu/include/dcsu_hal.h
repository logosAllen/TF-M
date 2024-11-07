/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __DCSU_HAL_H__
#define __DCSU_HAL_H__

#include "dcsu_drv.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum dcsu_rx_msg_error_t dcsu_hal_generate_soc_unique_id(void);
enum dcsu_rx_msg_error_t dcsu_hal_write_soc_area(uint32_t soc_area_offset, uint32_t *data,
                                              size_t data_size);
enum dcsu_rx_msg_error_t dcsu_hal_compute_integrity_check_soc_area(void);

#ifdef __cplusplus
}
#endif

#endif /* __DCSU_HAL_H__ */
