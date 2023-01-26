/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_DEV_H
#define CC3XX_DEV_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief ARM CC3XX device configuration structure
 */
struct cc3xx_dev_cfg_t {
    const uint32_t base;                         /*!< CC3XX base address */
    const struct {
        const uint32_t max_attempts;
        const uint32_t subsampling_rate;
        const uint32_t ring_oscillator_id;
    } rng;
};

/**
 * \brief ARM LCM device structure
 */
struct cc3xx_dev_t {
    const struct cc3xx_dev_cfg_t* const cfg;       /*!< CC3XX configuration */
};

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_DEV_H */
