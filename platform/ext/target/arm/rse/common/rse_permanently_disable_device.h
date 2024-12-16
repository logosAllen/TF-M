/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */

#ifndef __RSE_PERMANENTLY_DISABLE_DEVICE_H__
#define __RSE_PERMANENTLY_DISABLE_DEVICE_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_plat_err_t rse_permanently_disable_device(enum tfm_plat_err_t fatal_error);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_PERMANENTLY_DISABLE_DEVICE_H__ */
