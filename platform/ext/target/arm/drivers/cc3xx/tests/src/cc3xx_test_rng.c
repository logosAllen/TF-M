/*
 * Copyright (c) 2025, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_test_rng.h"
#include "cc3xx_dev.h"
#ifndef CC3XX_CONFIG_FILE
#include "cc3xx_config.h"
#else
#include CC3XX_CONFIG_FILE
#endif
#include "cc3xx_test_assert.h"

#include "cc3xx_test_utils.h"

#define WORDS_PER_SAMPLE 6
#define DUMMY_PATTERN 0xA5A5A5A5

enum rng_mode {
    EHR_MODE,
    DMA_MODE
};
struct {
    uint32_t subsampling_rate;   /*!< Number of rng_clk cycles between consecutive
                                      ROSC samples */
    enum cc3xx_rng_rosc_id_t id; /*!< Selected ring oscillator (ROSC) */
} g_rosc_config = {
    .subsampling_rate = CC3XX_CONFIG_RNG_SUBSAMPLING_RATE,
    .id = CC3XX_CONFIG_RNG_RING_OSCILLATOR_ID};

static void clear_rng_sram(size_t word_count) {
    /* Clear SRAM */
    P_CC3XX->host_sram.sram_addr = 0;
    for(size_t idx = 0; idx < word_count; idx++) {
        while(!P_CC3XX->host_sram.sram_data_ready) {}
        P_CC3XX->host_sram.sram_data = 0;
    }
}

void rng_sram_rw_test(struct test_result_t *ret) {
    const size_t word_count = 64;

    /* Clear SRAM */
    clear_rng_sram(word_count);

    /* Write pattern to SRAM */
    P_CC3XX->host_sram.sram_addr = 0;
    for(size_t idx = 0; idx < word_count; idx++) {
        while(!P_CC3XX->host_sram.sram_data_ready) {}
        P_CC3XX->host_sram.sram_data = DUMMY_PATTERN;
    }

    /* Last word is null */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    P_CC3XX->host_sram.sram_data = 0;

    /* Readback pattern from SRAM */
    P_CC3XX->host_sram.sram_addr = 0;

    /* First read is always dummy */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    (void) P_CC3XX->host_sram.sram_data;

    for(size_t idx = 0; idx < word_count; idx++) {
        while(!P_CC3XX->host_sram.sram_data_ready) {}
        TEST_ASSERT(P_CC3XX->host_sram.sram_data == DUMMY_PATTERN,
                "RNG SRAM readback failed");
    }

    /* Last word should be null */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    TEST_ASSERT(P_CC3XX->host_sram.sram_data == 0,
            "RNG SRAM last word should be null");

    ret->val = TEST_PASSED;
}

static void trng_init_dma(size_t sample_cnt) {
    while(P_CC3XX->rng.rng_dma_status & 0x1U);

    /* n samples of 192-bits */
    P_CC3XX->rng.rng_dma_samples_num = sample_cnt;
    P_CC3XX->rng.rng_dma_sram_addr = 0x0U;
    P_CC3XX->rng.rng_dma_src_mask = 0x1U << g_rosc_config.id;
    P_CC3XX->rng.rng_dma_enable = 0x1U;
}

static void trng_init(enum rng_mode mode, size_t sample_cnt) {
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
        P_CC3XX->rng.sample_cnt1 = g_rosc_config.subsampling_rate;

    } while (P_CC3XX->rng.sample_cnt1 != g_rosc_config.subsampling_rate);

    /* Temporarily disable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x0U;

    /* Clear the interrupts */
    P_CC3XX->rng.rng_icr = 0x3FU;

    /* Mask all interrupts except EHR_VALID AND RNG_DMA_DONE */
    P_CC3XX->rng.rng_imr = 0x1EU;

    /* Set SOP_SEL to 0x1 */
    P_CC3XX->rng.trng_config = 0x1U << 2;

    if (mode == EHR_MODE) {
        /* Set the EHR mode */
        P_CC3XX->rng.trng_config |= g_rosc_config.id;
        (void) sample_cnt; /* EHR only produces one sample */
    } else if (mode == DMA_MODE) {
        /* Set the DMA mode */
        trng_init_dma(sample_cnt);
    } else {
        /* Invalid mode */
        return;
    }

    /* Enable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x1U;
}

static cc3xx_err_t trng_finish(void)
{
    /* Disable the random source */
    P_CC3XX->rng.rnd_source_enable = 0x0U;

    /* Disable clock */
    P_CC3XX->rng.rng_clk_enable = 0x0U;

    return CC3XX_ERR_SUCCESS;
}

static bool wait_for_trng(enum rng_mode mode) {
    volatile uint32_t *trng_done = (mode == EHR_MODE) ? &P_CC3XX->rng.rng_isr :
                                                        &P_CC3XX->rng.rng_dma_enable;
    uint32_t attempt_count = 0;

    /* Wait until the RNG has finished. Any status other than 0x1 indicates
     * that either the RNG hasn't finished or a statistical test has been
     * failed.
     */
    do {
        if (P_CC3XX->rng.rng_isr & 0xEU) {
            /* At least one test has failed, the buffer contents aren't random */

            /* Reset the bit counter */
            P_CC3XX->rng.rst_bits_counter = 0x1U;

            /* Clear the interrupt bits to restart generator */
            P_CC3XX->rng.rng_icr = 0x3FU;

            attempt_count++;
        }
    } while (!!(*trng_done & 0x1U) && attempt_count < CC3XX_CONFIG_RNG_MAX_ATTEMPTS);

    if (attempt_count == CC3XX_CONFIG_RNG_MAX_ATTEMPTS) {
        trng_finish();
        return false;
    }

    /* Make sure the interrupt is cleared before the generator is
    * restarted, to avoid a race condition with the hardware
    */
    /* Reset the bit counter */
    P_CC3XX->rng.rst_bits_counter = 0x1U;

    /* Make sure the interrupt is cleared before the generator is
        * restarted, to avoid a race condition with the hardware
        */
    P_CC3XX->rng.rng_icr = 0xFFFFFFFF;

    return true;
}

void trng_gen_to_sram(struct test_result_t *ret)
{
    uint32_t data, prev_data;
    const size_t sample_cnt = 0x5U; /* n sample of 192 bits */
    const size_t sample_words = sample_cnt * WORDS_PER_SAMPLE;

    /* 1 word of padding to check the rng generation limit*/
    clear_rng_sram(sample_words + 1);

    trng_init(DMA_MODE, sample_cnt);

    TEST_ASSERT(wait_for_trng(DMA_MODE), "rng generation failed");

    /* Readback */
    P_CC3XX->host_sram.sram_addr = 0;

    /* Dummy read */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    (void) P_CC3XX->host_sram.sram_data;

    /* Verify the generated samples */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    prev_data = P_CC3XX->host_sram.sram_data;
    TEST_ASSERT(!!prev_data, "faulty entropy");

    /* Don't read the first and last padding word */
    for(size_t idx = 0; idx < (sample_words - 1); idx++) {
        while(!P_CC3XX->host_sram.sram_data_ready) {}
        data = P_CC3XX->host_sram.sram_data;
        TEST_ASSERT(!!data && (data != prev_data), "faulty entropy");
        prev_data = data;
    }

    /* Last padding word should be null */
    while(!P_CC3XX->host_sram.sram_data_ready) {}
    TEST_ASSERT(!P_CC3XX->host_sram.sram_data, "last word should be null");

    trng_finish();

    ret->val = TEST_PASSED;
}

void trng_multi_gen_to_sram(struct test_result_t *ret) {
    size_t n_passes = 10;

    for (size_t idx = 0; idx < n_passes; idx++) {
        trng_gen_to_sram(ret);
    }
}

static struct test_t rng_tests[] = {
    {
        &rng_sram_rw_test,
        "CC3XX_RNG_SRAM_RW_TEST",
        "CC3XX RNG SRAM RW test",
    },
    {
        &trng_gen_to_sram,
        "CC3XX_RNG_GEN_TO_SRAM",
        "CC3XX RNG Gen entropy to SRAM",
    },
    {
        &trng_multi_gen_to_sram,
        "CC3XX_TRNG_MULTI_GEN_TO_SRAM",
        "CC3XX TRNG Multi Gen entropy to SRAM",
    },
};

void add_cc3xx_rng_tests_to_testsuite(struct test_suite_t *p_ts, uint32_t ts_size)
{
    cc3xx_add_tests_to_testsuite(rng_tests, ARRAY_SIZE(rng_tests), p_ts, ts_size);
}
