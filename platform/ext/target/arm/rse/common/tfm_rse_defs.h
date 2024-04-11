/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_RSE_DEFS_H__
#define __TFM_RSE_DEFS_H__

#include "tfm_plat_defs.h"

enum tfm_rse_err_t {
    TFM_RSE_ERR_MIN = TFM_PLAT_ERR_MAX,
    /* Following entry is only to ensure the error code of int size */
    TFM_RSE_ERR_FORCE_INT_SIZE = UINT_MAX
};

#endif /* __TFM_RSE_DEFS_H__ */