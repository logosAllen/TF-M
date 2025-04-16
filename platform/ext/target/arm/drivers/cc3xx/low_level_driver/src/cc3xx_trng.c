/*
 * Copyright (c) 2021-2025, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_trng.h"
#include "cc3xx_error.h"
#include "cc3xx_dev.h"
#include "cc3xx_trng.h"
#include "cc3xx_dma.h"
#include "cc3xx_stdlib.h"

#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#include "fatal_error.h"

#ifdef CC3XX_CONFIG_RNG_EXTERNAL_TRNG
#include "cc3xx_rng_external_trng.h"

void cc3xx_lowlevel_trng_init(void)
{
    trng_init();
}

cc3xx_err_t cc3xx_lowlevel_trng_get_random(uint32_t *entropy, size_t word_count)
{
    trng_get_random(entropy, word_count);
}

void cc3xx_lowlevel_trng_finish(void)
{
    trng_finish();
}
#else /* CC3XX_CONFIG_RNG_EXTERNAL_TRNG */

#define ROUND_UP(x, bound) ((((x) + bound - 1) / bound) * bound)

__PACKED_ENUM {
    EHR_VALID_INT = 0,
    AUTOCORR_ERR_INT,
    CRNGT_ERR_INT,
    VN_ERR_INT,
    WATCHDOG_INT,
    RNG_DMA_DONE_INT
};

#define TRNG_ERROR_MASK (1 << VN_ERR_INT | 1 << CRNGT_ERR_INT | \
                         1 << AUTOCORR_ERR_INT)

#define TRNG_ISR_MASK   (TRNG_ERROR_MASK | 1 << EHR_VALID_INT | \
                         1 << WATCHDOG_INT | 1 << RNG_DMA_DONE_INT)

#ifdef CC3XX_CONFIG_TRNG_DMA
#define TRNG_DONE_MASK                  (1U << RNG_DMA_DONE_INT)
#define CC3XX_RNG_SRAM_START_OFFSET     0
#else
#define TRNG_DONE_MASK                  (1U << EHR_VALID_INT)
#endif /* CC3XX_CONFIG_TRNG_DMA */

struct rosc_config_t {
    uint32_t subsampling_rate;   /* !< Number of rng_clk cycles between consecutive
                                  *    ROSC samples
                                  */
    enum cc3xx_rng_rosc_id_t id; /* !< Selected ring oscillator (ROSC) */
};

/**
 * @brief Object describing a TRNG state. Default values are set at
 *        build time, but can be overridden by calling \a cc3xx_lowlevel_rng_set_config
 *        for the ROSC config, and \a cc3xx_lowlevel_rng_set_debug_control to set
 *        the \a TRNG_DEBUG_CONTROL
 */
static struct {
    struct rosc_config_t rosc;   /*!< The Ring OSCillator configuration    */
    uint32_t debug_control;      /*!< The TRNG_DEBUG_CONTROL configuration */
#ifdef CC3XX_CONFIG_TRNG_COLLECT_STATISTCS
    size_t autocorr_err_stats;   /*!< AUTOCORR error counter */
    size_t crngt_err_stats;      /*!< CRNGT error counter */
    size_t vnc_err_stats;        /*!< VNC error counter */
#endif /* CC3XX_CONFIG_TRNG_COLLECT_STATISTCS */
} g_trng_state = {
    .rosc.subsampling_rate = CC3XX_CONFIG_RNG_SUBSAMPLING_RATE,
    .rosc.id = CC3XX_CONFIG_RNG_RING_OSCILLATOR_ID
};

#ifdef CC3XX_CONFIG_TRNG_COLLECT_STATISTCS
void cc3xx_lowlevel_trng_get_stats(struct cc3xx_trng_stats *stats)
{
    stats->autocorr_err_stats = g_trng_state.autocorr_err_stats;
    stats->crngt_err_stats = g_trng_state.crngt_err_stats;
    stats->vnc_err_stats = g_trng_state.vnc_err_stats;
}

void cc3xx_lowlevel_trng_clear_stats(void)
{
    g_trng_state.autocorr_err_stats = 0;
    g_trng_state.crngt_err_stats = 0;
    g_trng_state.vnc_err_stats = 0;
}
#endif /* CC3XX_CONFIG_TRNG_COLLECT_STATISTCS */

static inline bool is_trng_done(void)
{
    return !!(P_CC3XX->rng.rng_isr & TRNG_DONE_MASK);
}

static inline uint32_t trng_get_errors(void)
{
    return P_CC3XX->rng.rng_isr & TRNG_ERROR_MASK;
}

void cc3xx_lowlevel_trng_finish(void)
{
    /* Disable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x0U;

    /* Disable clock */
    P_CC3XX->rng.rng_clk_enable = 0x0U;
}

void cc3xx_lowlevel_trng_init(void)
{
    /* Enable clock */
    P_CC3XX->rng.rng_clk_enable = 0x1U;

    /* reset trng */
    P_CC3XX->rng.rng_sw_reset = 0x1U;

    /* Apparently there's no way to tell that the reset has finished, so just do
     * these things repeatedly until they succeed (and hence the reset has
     * finished). Works because the reset value of SAMPLE_CNT1 is 0xFFFF.
     */
    do {
        /* Enable clock */
        P_CC3XX->rng.rng_clk_enable = 0x1U;

        /* Set subsampling ratio */
        P_CC3XX->rng.sample_cnt1 = g_trng_state.rosc.subsampling_rate;

    } while (P_CC3XX->rng.sample_cnt1 != g_trng_state.rosc.subsampling_rate);

    /* Temporarily disable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x0U;

    /* Clear the interrupts */
    P_CC3XX->rng.rng_icr = TRNG_ISR_MASK;

    /* Mask all interrupts except RNG_DMA_DONE and EHR_VALID */
    P_CC3XX->rng.rng_imr = 0x1EU;

    /* Set SOP_SEL to 0x1 */
    P_CC3XX->rng.trng_config = 0x1U << 2;

#ifndef CC3XX_CONFIG_TRNG_DMA
    /* Select the oscillator ring (And set SOP_SEL to 0x1 as is mandatory) */
    P_CC3XX->rng.trng_config |= g_trng_state.rosc.id;
#endif

    /* Set debug control register for desired bypasses */
    P_CC3XX->rng.trng_debug_control = g_trng_state.debug_control;

    /* Enable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x1U;
}

#ifdef CC3XX_CONFIG_TRNG_DMA
static void trng_init_dma(size_t sample_count)
{
         /* Fill the RNG SRAM with entropy */
    P_CC3XX->rng.rng_dma_samples_num = sample_count;
    P_CC3XX->rng.rng_dma_sram_addr = 0x0U;
    P_CC3XX->rng.rng_dma_src_mask = 0x1U << g_trng_state.rosc.id;
    P_CC3XX->rng.rng_dma_enable = 0x1U;
}

static void trng_copy_entropy(uint32_t *entropy, size_t word_count)
{
    cc3xx_lowlevel_dma_copy_data_from_rng_sram(entropy,
                                               CC3XX_RNG_SRAM_START_OFFSET,
                                               word_count * sizeof(uint32_t));
}
#else
static void trng_copy_entropy(uint32_t *entropy, size_t word_count)
{
    /* Reading the EHR_DATA restarts the generator */

    for (size_t idx = 0; idx < CC3XX_TRNG_WORDS_PER_SAMPLE; idx++) {
        entropy[idx] = P_CC3XX->rng.ehr_data[idx];
    }
}
#endif /* CC3XX_CONFIG_TRNG_DMA */

static inline void trng_double_subsampling_rate(void)
{
    uint64_t product = (uint64_t)g_trng_state.rosc.subsampling_rate * 2ULL;

    g_trng_state.rosc.subsampling_rate = (product > UINT32_MAX) ? UINT32_MAX :
                                                                  (uint32_t) product;
}

static void trng_bump_rosc_id_and_subsampling_rate(void)
{
    if (g_trng_state.rosc.id == CC3XX_RNG_ROSC_ID_3 &&
        g_trng_state.rosc.subsampling_rate == UINT32_MAX) {
        /* Cannot bump further */
        return;
    }

    if (g_trng_state.rosc.id < CC3XX_RNG_ROSC_ID_3) {
        /* For each subsampling rate, bump the rosc id */
        g_trng_state.rosc.id++;
    } else {
        /* Double the subsampling rate when rosc id is at its max*/
        g_trng_state.rosc.id = CC3XX_RNG_ROSC_ID_0;
        trng_double_subsampling_rate();
    }
}

static bool trng_error_handler(void)
{
    uint32_t trng_errors = trng_get_errors();
#ifdef CC3XX_CONFIG_TRNG_DMA
    size_t dma_samples_num;
#endif

    if (!trng_errors) {
        /* No errors to handle */
        return false;
    }

#ifdef CC3XX_CONFIG_TRNG_COLLECT_STATISTCS
    g_trng_state.autocorr_err_stats += (trng_errors & (1 << AUTOCORR_ERR_INT)) ? 1U : 0;
    g_trng_state.crngt_err_stats += (trng_errors & (1 << CRNGT_ERR_INT)) ? 1U : 0;
    g_trng_state.vnc_err_stats += (trng_errors & (1 << VN_ERR_INT)) ? 1U : 0;
#endif /* CC3XX_CONFIG_TRNG_COLLECT_STATISTCS */

#ifdef CC3XX_CONFIG_TRNG_DMA
    /* Get the requested sample count before resetting the TRNG */
    dma_samples_num = P_CC3XX->rng.rng_dma_samples_num;
#endif

    /* Disable random source before resetting the bit counter */
    P_CC3XX->rng.rnd_source_enable = 0x0U;

    /* Reset the bit counter */
    P_CC3XX->rng.rst_bits_counter = 0x1U;

    /* Clear the interrupt bits */
    P_CC3XX->rng.rng_icr = 0xFFFFFFFF;

    /* Bump the rosc id and subsampling rate */
    trng_bump_rosc_id_and_subsampling_rate();

    /* Restart TRNG */
    cc3xx_lowlevel_trng_init();

#ifdef CC3XX_CONFIG_TRNG_DMA
    trng_init_dma(dma_samples_num);
#endif

    return true;
}

static cc3xx_err_t trng_wait_for_entropy(void)
{
    uint32_t attempt_count = 0;

    /* Wait until the RNG has finished. Any status other than 0x1 indicates
     * that either the RNG hasn't finished or a statistical test has been
     * failed.
     */
    do {
        if (trng_error_handler()) {
            attempt_count++;
        }
    } while (!is_trng_done() && attempt_count < CC3XX_CONFIG_RNG_MAX_ATTEMPTS);

    if (attempt_count == CC3XX_CONFIG_RNG_MAX_ATTEMPTS) {
        cc3xx_lowlevel_trng_finish();
        FATAL_ERR(CC3XX_ERR_RNG_TOO_MANY_ATTEMPTS);
        return CC3XX_ERR_RNG_TOO_MANY_ATTEMPTS;
    }

    /* Reset the bit counter */
    P_CC3XX->rng.rst_bits_counter = 0x1U;

    /* Make sure the interrupt is cleared before the generator is
     * restarted, to avoid a race condition with the hardware
     */
    P_CC3XX->rng.rng_icr = 0xFFFFFFFF;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_lowlevel_trng_get_random(uint32_t *entropy, size_t word_count)
{
    cc3xx_err_t err;

    if (!g_trng_state.rosc.subsampling_rate) {
        FATAL_ERR(CC3XX_ERR_RNG_INVALID_TRNG_CONFIG);
        return CC3XX_ERR_RNG_INVALID_TRNG_CONFIG;
    }

#ifdef CC3XX_CONFIG_TRNG_DMA
    size_t dma_samples_num = ROUND_UP(word_count, CC3XX_TRNG_WORDS_PER_SAMPLE) /
                             CC3XX_TRNG_WORDS_PER_SAMPLE;

    assert(word_count <= CC3XX_TRNG_SRAM_MAX_WORDS);

    trng_init_dma(dma_samples_num);
#else
    assert(word_count == CC3XX_TRNG_WORDS_PER_SAMPLE);
#endif /* CC3XX_CONFIG_TRNG_DMA */

    err = trng_wait_for_entropy();
    if (err != CC3XX_ERR_SUCCESS) {
        return err;
    }

    trng_copy_entropy(entropy, word_count);

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_lowlevel_trng_set_config(enum cc3xx_rng_rosc_id_t rosc_id,
                                           uint32_t subsampling_rate)
{
    if (!((rosc_id >= CC3XX_RNG_ROSC_ID_0) && (rosc_id <= CC3XX_RNG_ROSC_ID_3))) {
        FATAL_ERR(CC3XX_ERR_RNG_INVALID_TRNG_CONFIG);
        return CC3XX_ERR_RNG_INVALID_TRNG_CONFIG;
    }

    g_trng_state.rosc.id = rosc_id;
    g_trng_state.rosc.subsampling_rate = subsampling_rate;

    return CC3XX_ERR_SUCCESS;
}

void cc3xx_lowlevel_trng_set_hw_test_bypass(enum cc3xx_trng_autocorr_test_state autocorr_state,
                                            enum cc3xx_trng_crngt_test_state crngt_state,
                                            enum cc3xx_trng_vnc_test_state vnc_state)
{
    uint32_t hw_entropy_tests_control = 0x0UL;

    hw_entropy_tests_control |= (autocorr_state == CC3XX_TRNG_AUTOCORR_TEST_BYPASS) ? (1UL << 3)
                                                                                    : 0x0UL;
    hw_entropy_tests_control |= (crngt_state == CC3XX_TRNG_CRNGT_TEST_BYPASS) ? (1UL << 2)
                                                                              : 0x0UL;
    hw_entropy_tests_control |= (vnc_state == CC3XX_TRNG_VNC_TEST_BYPASS) ? (1UL << 1)
                                                                          : 0x0UL;

    g_trng_state.debug_control = hw_entropy_tests_control;
}
#endif /* CC3XX_CONFIG_RNG_EXTERNAL_TRNG */
