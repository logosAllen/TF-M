/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_dma.h"

#include "cc3xx_reg_defs.h"
#include "cc3xx_engine_state.h"

cc3xx_err_t cc3xx_dma_copy_data(struct cc3xx_dev_t *dev, void* dest,
                                const void* src, size_t length)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;
    cc3xx_err_t err;

    if (cc3xx_engine_in_use) {
        /* Since the copy operation isn't restartable, just check that the
         * engine isn't in use when we begin.
         */
        return CC3XX_ERR_ENGINE_IN_USE;
    }

    /* Enable the DMA clock */
    p_cc3xx->misc.dma_clk_enable = 0x1U;

    /* Wait for the crypto engine to be ready */
    while (p_cc3xx->cc_ctl.crypto_busy) {}

    /* Set the crypto engine to the PASSTHROUGH engine */
    p_cc3xx->cc_ctl.crypto_ctl = 0b00000U;

    /* Set output target */
    err = cc3xx_dma_set_output(dev, dest, length);
    if (err != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    /* This starts the copy */
    err = cc3xx_dma_input_data(dev, src, length);

out:
    /* Disable the DMA clock */
    p_cc3xx->misc.dma_clk_enable = 0x0U;

    return err;
}

cc3xx_err_t cc3xx_dma_input_data(struct cc3xx_dev_t *dev, const void* buf,
                                 size_t length)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;

    /* There's a max size of data the DMA can deal with */
    if (length >= 0x10000) {
        return CC3XX_ERR_INVALID_DATA;
    }

    /* Mask a sensible set of the host interrupts */
    p_cc3xx->host_rgf.host_rgf_imr = 0xFF0U;

    /* Reset the AXI_ERROR and SYM_DMA_COMPLETED interrupts */
    p_cc3xx->host_rgf.host_rgf_icr |= 0x900U;

    /* Set the data source */
    p_cc3xx->din.src_lli_word0 = (uint32_t)buf;
    /* Writing the length triggers the DMA */
    p_cc3xx->din.src_lli_word1 = length;

    /* Wait for the DMA to complete (The SYM_DMA_COMPLETED interrupt to be
     * asserted)
     */
    while (!(p_cc3xx->host_rgf.host_rgf_irr & 0x800U)){
        if (p_cc3xx->host_rgf.host_rgf_irr & 0x100U) {
            return CC3XX_ERR_GENERIC_ERROR;
        }
    }

    /* Reset the SYM_DMA_COMPLETED interrupt */
    p_cc3xx->host_rgf.host_rgf_icr = 0x800U;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_dma_set_output(struct cc3xx_dev_t *dev, void* buf,
                                 size_t length)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;

    /* Set the data target */
    p_cc3xx->dout.dst_lli_word0 = (uint32_t)buf;

    /* And the length */
    p_cc3xx->dout.dst_lli_word1 = length;

    return CC3XX_ERR_SUCCESS;
}
