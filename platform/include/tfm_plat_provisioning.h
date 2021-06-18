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

void tfm_plat_provisioning_check_for_dummy_keys(void);

int tfm_plat_provisioning_is_required(void);

enum tfm_plat_err_t tfm_plat_provisioning_perform(void);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_PROVISIONING_H__ */
