/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_rng.h"

#include "cc3xx_error.h"
#include "cc3xx_reg_defs.h"

#include <stdint.h>
#include <stddef.h>
#include <string.h>

cc3xx_err_t cc3xx_rng_init(struct cc3xx_dev_t *dev)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;

    /* Enable clock */
    p_cc3xx->rng.rng_clk_enable = 0x1U;

    /* reset trng */
    p_cc3xx->rng.rng_sw_reset = 0x1U;

    /* Apparently there's no way to tell that the reset has finished, so just do
     * these things repeatedly until they succeed (and hence the reset has
     * finished). Works because the reset value of SAMPLE_CNT1 is 0xFFFF.
     */
    do {
        /* Enable clock */
        p_cc3xx->rng.rng_clk_enable = 0x1U;

        /* Set subsampling ratio */
        p_cc3xx->rng.sample_cnt1 = dev->cfg->rng.subsampling_rate;

    } while (p_cc3xx->rng.sample_cnt1 != dev->cfg->rng.subsampling_rate);

    /* Temporarily disable the random source */
    p_cc3xx->rng.rnd_source_enable = 0x0U;

    /* Clear the interrupts */
    p_cc3xx->rng.rng_icr = 0x3FU;

    /* Mask all interrupts except EHR_VALID */
    p_cc3xx->rng.rng_imr = 0x3EU;

    /* Select the oscillator ring (And set SOP_SEL to 0x1 as is mandatory) */
    p_cc3xx->rng.trng_config = dev->cfg->rng.ring_oscillator_id | (0x1U << 2);

    /* Set debug control register to no bypasses */
    p_cc3xx->rng.trng_debug_control = 0x0U;

    /* Enable the random source */
    p_cc3xx->rng.rnd_source_enable = 0x1U;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_rng_finish(struct cc3xx_dev_t *dev)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;

    /* Disable the random source */
    p_cc3xx->rng.rnd_source_enable = 0x0U;

    /* Disable clock */
    p_cc3xx->rng.rng_clk_enable = 0x0U;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_rng_get_random(struct cc3xx_dev_t *dev, uint8_t* buf,
                                 size_t length)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;
    uint32_t attempt_count = 0;
    uint32_t idx;

    /* The cc312 generates 192 bits of entropy, which is used as 24 bytes */
    for (int byte_am = 0; byte_am < length; byte_am += 24) {
        uint32_t tmp_buf[6];
        int copy_size = 0;

        /* Wait until the RNG has finished. Any status other than 0x1 indicates
         * that either the RNG hasn't finished or a statistical test has been
         * failed.
         */
        do {
            if (p_cc3xx->rng.rng_isr & 0xEU) {
                /* At least one test has failed - the buffer contents aren't
                 * random.
                 */

                /* Reset EHR registers */
                p_cc3xx->rng.rst_bits_counter = 0x1U;

                /* Clear the interrupt bits to restart generator */
                p_cc3xx->rng.rng_icr = 0x3FU;

                attempt_count++;
            }
        } while ((! (p_cc3xx->rng.rng_isr & 0x1U))
                 && attempt_count < dev->cfg->rng.max_attempts);

        if (attempt_count == dev->cfg->rng.max_attempts) {
            cc3xx_rng_finish(dev);
            return CC3XX_ERR_GENERIC_ERROR;
        }

        for (idx = 0; idx < 6; idx++) {
            tmp_buf[idx] = p_cc3xx->rng.ehr_data[idx];
        }

        /* Reset EHR register */
        p_cc3xx->rng.rst_bits_counter = 0x1U;

        /* Clear the interrupt bits to restart generator */
        p_cc3xx->rng.rng_icr = 0xFFFFFFFF;

        copy_size = length > byte_am + 24 ? 24 : (length - byte_am);
        memcpy(buf + byte_am, (uint8_t*)tmp_buf, copy_size);
    }

    return CC3XX_ERR_SUCCESS;
}
