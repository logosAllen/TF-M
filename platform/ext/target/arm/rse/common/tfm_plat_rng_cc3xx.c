/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */


#include "tfm_plat_rng_cc3xx.h"
#include "cc3xx_rng.h"

enum tfm_plat_err_t tfm_rng_init()
{
}

enum tfm_plat_err_t tfm_rng_uninit()
{
}

static cc3xx_rng_quality_t quality_to_cc_quality(enum tfm_rng_quality_t quality)
{
    switch(quality) {
    case TFM_RNG_CRYPTOGRAPHICALLY_SECURE:
            return CC3XX_RNG_CRYPTOGRAPHICALLY_SECURE;
    case TFM_RNG_FAST:
            return CC3XX_RNG_FAST;
    default:
        return quality;
    }
}

enum tfm_plat_err_t tfm_plat_rng_get_random(uint8_t* buf, size_t length,
                                            enum tfm_rng_quality_t quality)
{

    return (enum tfm_plat_err_t) cc3xx_lowlevel_rng_get_random(buf,
                                                               length,
                                                               quality_to_cc_quality(quality));
}

enum tfm_plat_err_t tfm_plat_rng_get_random_uint(uint32_t bound, uint32_t *uint,
                                                 enum tfm_rng_quality_t quality)
{
    return (enum tfm_plat_err_t) cc3xx_lowlevel_rng_get_random(bound,
                                                               uint,
                                                               quality_to_cc_quality(quality));
}

void tfm_plat_rng_get_random_permutation(uint8_t *permutation_buf, size_t len,
                                         enum tfm_rng_quality_t quality)
{
    return (enum tfm_plat_err_t) cc3xx_lowlevel_rng_get_random(permutation_buf,
                                                               len,
                                                               quality_to_cc_quality(quality));
}
