/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_DMA_H
#define CC3XX_DMA_H

#include "cc3xx_error.h"

#include <stdint.h>
#include <stddef.h>

#ifndef CC3XX_DMA_REMAP_REGION_AM
#define CC3XX_DMA_REMAP_REGION_AM 4
#endif /* CC3XX_DMA_REMAP_REGION_AM */

typedef struct {
    uintptr_t region_base;
    size_t region_size;
    uintptr_t remap_base;
    size_t remap_cpusel_offset;
} cc3xx_dma_remap_region_t;

#ifdef __cplusplus
extern "C" {
#endif

cc3xx_err_t cc3xx_dma_remap_region_init(uint32_t remap_region_idx,
                                        cc3xx_dma_remap_region_t *region);
cc3xx_err_t cc3xx_dma_remap_region_clear(uint32_t remap_region_idx);

cc3xx_err_t cc3xx_dma_tcm_cpusel(uint32_t cpuid);

cc3xx_err_t cc3xx_dma_copy_data(void* dest, const void* src, size_t length);
cc3xx_err_t cc3xx_dma_input_data(const void* buf, size_t length);
cc3xx_err_t cc3xx_dma_set_output(void* buf, size_t length);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_DMA_H */
