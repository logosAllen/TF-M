/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "boot_dma.h"
#include "cmsis_compiler.h"

__WEAK int32_t boot_dma_memcpy(uint32_t src_addr,
                               uint32_t dest_addr,
                               uint32_t size,
                               uint32_t channel_idx)
{
    /* Default implementation - No dma support */
    return -1;
}

__WEAK enum tfm_plat_err_t boot_dma_init_cfg(void)
{
    return TFM_PLAT_ERR_SUCCESS;
}
