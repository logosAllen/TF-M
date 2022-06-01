/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_hal.h"

enum tfm_plat_err_t tfm_spm_hal_dma_memcpy(void *dst, const void *src,
                                           size_t len)
{
    return TFM_PLAT_ERR_UNSUPPORTED;
}
