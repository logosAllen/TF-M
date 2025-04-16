/*
 * Copyright (c) 2025, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_TRNG_H
#define CC3XX_TRNG_H

#ifndef CC3XX_CONFIG_FILE
#include "cc3xx_config.h"
#else
#include CC3XX_CONFIG_FILE
#endif

#include "cc3xx_error.h"

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef __PACKED_ENUM
#define __PACKED_ENUM enum __attribute__((packed))
#endif

/* TRNG generate entropy in 192-bit samples */
#define CC3XX_TRNG_WORDS_PER_SAMPLE (sizeof(P_CC3XX->rng.ehr_data) / sizeof(uint32_t))

#ifdef CC3XX_CONFIG_TRNG_DMA
#define CC3XX_RNG_SRAM_SIZE         2048 /* 2KiB */
#define CC3XX_RNG_SRAM_SIZE_WORDS   (CC3XX_RNG_SRAM_SIZE / sizeof(uint32_t))

/* Align the SRAM to sample size for simplicity */
#define CC3XX_TRNG_SRAM_MAX_SAMPLES (CC3XX_RNG_SRAM_SIZE_WORDS / CC3XX_TRNG_WORDS_PER_SAMPLE)
#define CC3XX_TRNG_SRAM_MAX_WORDS (CC3XX_TRNG_SRAM_MAX_SAMPLES * CC3XX_TRNG_WORDS_PER_SAMPLE)
#endif /* CC3XX_CONFIG_TRNG_DMA */

/**
 * @brief: Indicates that the autocorrelation test failed four times in a row.
 *         When AUTOCORR_ERR is set, TRNG ceases to function until next reset.
 *
 */
__PACKED_ENUM cc3xx_trng_autocorr_test_state {
    CC3XX_TRNG_AUTOCORR_TEST_ACTIVE,
    CC3XX_TRNG_AUTOCORR_TEST_BYPASS
};

/**
 * @brief: Indicates CRNGT in the TRNG test failed. Failure occurs when two
 *         consecutive blocks of 16 collected bits are equal.
 *
 */
__PACKED_ENUM cc3xx_trng_crngt_test_state {
    CC3XX_TRNG_CRNGT_TEST_ACTIVE,
    CC3XX_TRNG_CRNGT_TEST_BYPASS
};

/**
 * @brief: Indicates von Neumann balancer error. Error in von Neumann balancer
 *         occurs if all 32 of the consecutive collected bits are identical.
 *
 */
__PACKED_ENUM cc3xx_trng_vnc_test_state {
    CC3XX_TRNG_VNC_TEST_ACTIVE,
    CC3XX_TRNG_VNC_TEST_BYPASS
};

#ifdef CC3XX_CONFIG_TRNG_COLLECT_STATISTCS
struct cc3xx_trng_stats {
    size_t autocorr_err_stats;
    size_t crngt_err_stats;
    size_t vnc_err_stats;
};
#endif /* CC3XX_CONFIG_TRNG_COLLECT_STATISTCS */

/**
 * @brief The type describes the IDs of the available ring oscillators (ROSCs) from
 *        which entropy can be generated.
 *
 * @note  If an external TRNG is used then these defines do not apply
 *
 */

__PACKED_ENUM cc3xx_rng_rosc_id_t {
    CC3XX_RNG_ROSC_ID_0 = 0,    /*!< ROSC ID 0 */
    CC3XX_RNG_ROSC_ID_1 = 1,    /*!< ROSC ID 1 */
    CC3XX_RNG_ROSC_ID_2 = 2,    /*!< ROSC ID 2 */
    CC3XX_RNG_ROSC_ID_3 = 3,    /*!< ROSC ID 3 */
};

/**
 * @brief                       Sets the configuration (ROSC_ID, subsampling rate) for
 *                              the usage of the TRNG by the other APIs used by this
 *                              module. If this is not called, default parameters
 *                              defined at build time will be used, i.e.
 *                              (CC3XX_CONFIG_RNG_RING_OSCILLATOR_ID,
 *                              CC3XX_CONFIG_RNG_SUBSAMPLING_RATE)
 *
 * @note                        If an external TRNG is used then this function is not available
 *
 * @param[in] rosc_id           ROSC ID to be used, a number between 0 and 3
 * @param[in] subsampling_rate  Specifies the number of rng_clk cycles between collection
 *                              of consecutive samples of the selected ring oscillator
 *
 * @return cc3xx_err_t          CC3XX_ERR_SUCCESS on success, or
 *                              CC3XX_ERR_RNG_INVALID_TRNG_CONFIG if invalid parameters
 *                              are passed
 */
cc3xx_err_t cc3xx_lowlevel_trng_set_config(enum cc3xx_rng_rosc_id_t rosc_id,
                                          uint32_t subsampling_rate);
/**
 * @brief                       Sets the TRNG_DEBUG_CONTROL register to bypass mode for the
 *                              respective HW tests
 *
 * @note                        If an external TRNG is used then this function is not available
 *
 * @param[in] autocorr_state    Set to \a CC3XX_TRNG_AUTOCORR_TEST_BYPASS to bypass the AUTOCORR test
 * @param[in] crngt_state       Set to \a CC3XX_TRNG_CRNGT_TEST_BYPASS to bypass the CRNGT test
 * @param[in] vnc_state         Set to \a CC3XX_TRNG_VNC_TEST_BYPASS to bypass the VNC test
 *
 */
void cc3xx_lowlevel_trng_set_hw_test_bypass(enum cc3xx_trng_autocorr_test_state autocorr_state,
                                            enum cc3xx_trng_crngt_test_state crngt_state,
                                            enum cc3xx_trng_vnc_test_state vnc_state);

#ifdef CC3XX_CONFIG_TRNG_COLLECT_STATISTCS
/**
 * @brief                       Gets the TRNG error counters
 *
 * @param[in] stats             statistics structure to be populated with current error counters.
 *
 */
void cc3xx_lowlevel_trng_get_stats(struct cc3xx_trng_stats *stats);

/**
 * @brief                      Clears the TRNG error counters.
 *
 */
void cc3xx_lowlevel_trng_clear_stats(void);
#endif /* CC3XX_CONFIG_TRNG_COLLECT_STATISTCS */

/**
 * @brief                       Initialises the TRNG and starts the random source
 *
 */
void cc3xx_lowlevel_trng_init(void);

/**
 * @brief                        Requires an amount of entropy from the TRNG.
 *
 * @param[out] entropy           Buffer containing the requested entropy
 * @param[in]  entropy_len       Size in words of the \p entropy buffer.
 *
 * @return                       CC3XX_ERR_SUCCESS on success, another
 *                               cc3xx_err_t on error.
 */
cc3xx_err_t cc3xx_lowlevel_trng_get_random(uint32_t *buf, size_t word_count);

/**
 * @brief                        Turns off the TRNG clock and the random source to save power.
 *
 */
void cc3xx_lowlevel_trng_finish(void);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_TRNG_H */
