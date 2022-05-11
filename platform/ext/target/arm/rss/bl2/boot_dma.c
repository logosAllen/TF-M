/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "bootutil/bootutil_log.h"
#include "boot_dma.h"
#include "dma350_drv.h"
#include "dma350_ch_drv.h"
#include "dma350_lib.h"
#include "dma350_checker_layer.h"
#include "cmsis.h"
#include "tfm_plat_defs.h"
#include "tfm_peripherals_def.h"
#include "device_definition.h"

#define BOOT_DMA0_COMBINED_S_SIGNAL                             (24)
#define BOOT_DMA_NUM_CHANNELS                                   (4)

extern struct dma350_dev_t DMA350_DMA0_DEV_S;
extern struct dma350_ch_dev_t DMA350_DMA0_CH0_DEV_S;
extern struct dma350_ch_dev_t DMA350_DMA0_CH1_DEV_S;
extern struct dma350_ch_dev_t DMA350_DMA0_CH2_DEV_S;
extern struct dma350_ch_dev_t DMA350_DMA0_CH3_DEV_S;

static struct dma350_ch_dev_t *dma350_channel_list[BOOT_DMA_NUM_CHANNELS] =
{
    &DMA350_DMA0_CH0_DEV_S,
    &DMA350_DMA0_CH1_DEV_S,
    &DMA350_DMA0_CH2_DEV_S,
    &DMA350_DMA0_CH3_DEV_S
};

/* ADA DMA checker layer has to know the TCM remaps */
const struct dma350_remap_range_t dma350_address_remap_list[] = {
    {.begin = 0x0A000000, .end = 0x0AFFFFFF, .offset = -0x0A000000},
    {.begin = 0x1A000000, .end = 0x1AFFFFFF, .offset = -0x0A000000},
    {.begin = 0x24000000, .end = 0x24FFFFFF, .offset = -0x04000000},
    {.begin = 0x34000000, .end = 0x34FFFFFF, .offset = -0x04000000}
};

const struct dma350_remap_list_t dma350_address_remap = {
    .size = sizeof(dma350_address_remap_list)/
                                           sizeof(dma350_address_remap_list[0]),
    .map = dma350_address_remap_list
};

/*------------------- DMA configuration functions -------------------------*/
enum tfm_plat_err_t boot_dma_init_cfg(void)
{
    enum dma350_error_t dma_err;
    enum dma350_ch_error_t ch_err;
    struct dma350_ch_dev_t *dma_ch_ptr;
    uint32_t ch_idx;

    dma_err = dma350_init(&DMA350_DMA0_DEV_S);
    if (dma_err != DMA350_ERR_NONE) {
        BOOT_LOG_ERR("DMA350_DMA0_DEV_S init failed!");
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    for (ch_idx = 0; ch_idx < BOOT_DMA_NUM_CHANNELS; ch_idx++) {
        dma_ch_ptr = dma350_channel_list[ch_idx];

        ch_err = dma350_ch_init(dma_ch_ptr);
        if (ch_err != DMA350_CH_ERR_NONE) {
            BOOT_LOG_ERR("DMA350_DMA0_CH%u_DEV_S init failed!", ch_idx);
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }

        ch_err = dma350_set_ch_privileged(&DMA350_DMA0_DEV_S, ch_idx);
        if (ch_err != DMA350_CH_ERR_NONE) {
            BOOT_LOG_ERR("Failed to set DMA350_DM0 channel:%u privileged!",
                         ch_idx);
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }

        ch_err = dma350_set_ch_secure(&DMA350_DMA0_DEV_S, ch_idx);
        if (ch_err != DMA350_CH_ERR_NONE) {
            BOOT_LOG_ERR("Failed to set DMA350_DM0 channel:%u secure!",
                         ch_idx);
            return TFM_PLAT_ERR_SYSTEM_ERR;
        }

        /* Use combined secure interrupt because there are no channel IRQs */
        DMA350_DMA0_DEV_S.cfg->dma_sec_ctrl->SEC_CTRL |= 0x1UL;
        DMA350_DMA0_DEV_S.cfg->dma_nsec_ctrl->NSEC_CTRL |= 0x1UL;

        dma350_ch_set_src_trans_unprivileged(dma_ch_ptr);
        dma350_ch_set_src_trans_secure(dma_ch_ptr);
        dma350_ch_set_des_trans_unprivileged(dma_ch_ptr);
        dma350_ch_set_des_trans_secure(dma_ch_ptr);
    }

    return TFM_PLAT_ERR_SUCCESS;
}

int32_t boot_dma_memcpy(uint32_t src_addr,
                        uint32_t dest_addr,
                        uint32_t size,
                        uint32_t ch_idx)
{
    struct dma350_ch_dev_t *dma_ch_ptr;
    enum dma350_lib_error_t dma_config_ret_val =
                                             DMA350_LIB_ERR_INVALID_CONFIG_TYPE;

    if (ch_idx  >= BOOT_DMA_NUM_CHANNELS) {
        BOOT_LOG_ERR("[DMA350 BL2] Input dma channel: %u is invalid \r\n",
                     ch_idx);
        return -1;
    }

    dma_ch_ptr = dma350_channel_list[ch_idx];
    dma_config_ret_val = dma350_memcpy(dma_ch_ptr,
                                       (void *)src_addr,
                                       (void *)dest_addr,
                                       size,
                                       DMA350_LIB_EXEC_BLOCKING);

    if(dma_config_ret_val != 0) {
        BOOT_LOG_ERR("[DMA350 BL2] dma350_memcpy return value: 0x%x",
                     dma_config_ret_val);
        BOOT_LOG_ERR("[DMA350 BL2] Fail to copy %u bytes from 0x%x to 0x%x",
                     size, src_addr, dest_addr);
        return -1;
    }

    return 0;
}
