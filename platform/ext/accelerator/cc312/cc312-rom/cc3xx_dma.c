/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_dma.h"

#include "cc3xx_dev.h"
#include "cc3xx_engine_state.h"

cc3xx_err_t cc3xx_dma_copy_data(void* dest, const void* src, size_t length)
{
    cc3xx_err_t err;

    if (cc3xx_engine_in_use) {
        /* Since the copy operation isn't restartable, just check that the
         * engine isn't in use when we begin.
         */
        return CC3XX_ERR_ENGINE_IN_USE;
    }

    /* Enable the DMA clock */
    P_CC3XX->misc.dma_clk_enable = 0x1U;

    /* Wait for the crypto engine to be ready */
    while (P_CC3XX->cc_ctl.crypto_busy) {}

    /* Set the crypto engine to the PASSTHROUGH engine */
    P_CC3XX->cc_ctl.crypto_ctl = 0b00000U;

    /* Set output target */
    err = cc3xx_dma_set_output(dest, length);
    if (err != CC3XX_ERR_SUCCESS) {
        goto out;
    }

    /* This starts the copy */
    err = cc3xx_dma_input_data(src, length);

out:
    /* Disable the DMA clock */
    P_CC3XX->misc.dma_clk_enable = 0x0U;

    return err;
}

cc3xx_err_t cc3xx_dma_input_data(const void* buf, size_t length)
{

    /* There's a max size of data the DMA can deal with */
    if (length >= 0x10000) {
        return CC3XX_ERR_INVALID_DATA;
    }

    /* Mask a sensible set of the host interrupts */
    P_CC3XX->host_rgf.host_rgf_imr = 0xFF0U;

    /* Reset the AXI_ERROR and SYM_DMA_COMPLETED interrupts */
    P_CC3XX->host_rgf.host_rgf_icr |= 0x900U;

    /* Set the data source */
    P_CC3XX->din.src_lli_word0 = (uint32_t)buf;
    /* Writing the length triggers the DMA */
    P_CC3XX->din.src_lli_word1 = length;

    /* Wait for the DMA to complete (The SYM_DMA_COMPLETED interrupt to be
     * asserted)
     */
    while (!(P_CC3XX->host_rgf.host_rgf_irr & 0x800U)){
        if (P_CC3XX->host_rgf.host_rgf_irr & 0x100U) {
            return CC3XX_ERR_GENERIC_ERROR;
        }
    }

    /* Reset the SYM_DMA_COMPLETED interrupt */
    P_CC3XX->host_rgf.host_rgf_icr = 0x800U;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_dma_set_output(void* buf, size_t length)
{

    /* Set the data target */
    P_CC3XX->dout.dst_lli_word0 = (uint32_t)buf;

    /* And the length */
    P_CC3XX->dout.dst_lli_word1 = length;

    return CC3XX_ERR_SUCCESS;
}
