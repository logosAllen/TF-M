/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_DEVICE_ID_H__
#define __TFM_PLAT_DEVICE_ID_H__
/**
 * \note The interfaces defined in this file must be implemented for each
 *       SoC.
 */

#include <stdint.h>
#include "tfm_plat_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \def DEVICE_ID_SIZE
 *
 * \brief Size of device ID in bytes used for test.
 */
#define DEVICE_ID_SIZE (16u)

/*!
 * \def DEVICE_ID_FOR_TEST
 *
 * \brief Fixed value for device ID used for test.
 */
#define DEVICE_ID_FOR_TEST    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, \
                              0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF

/**
 * \brief Get Universal Entity ID (UEID) of the device. It identifies the entire
 *        device or a submodule or subsystem. Must be universally and globally
 *        unique. Variable length with a maximum size of 33 bytes: 1 type byte
 *        and 256 bits.
 *
 * \param[in]  size The required size of device id in bytes
 * \param[out] buf  Pointer to the buffer to store the device id
 *
 * \return  TFM_PLAT_ERR_SUCCESS if the device id read correctly. Otherwise,
 *          it returns TFM_PLAT_ERR_SYSTEM_ERR.
 */
enum tfm_plat_err_t tfm_plat_get_device_id(uint32_t size, uint8_t *buf);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_DEVICE_ID_H__ */
