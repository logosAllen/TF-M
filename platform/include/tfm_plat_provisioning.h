/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_PROVISIONING_H__
#define __TFM_PLAT_PROVISIONING_H__

#include "tfm_plat_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_plat_err_t tfm_plat_do_provision(void);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_PROVISIONING_H__ */
