/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_RNG_H__
#define __TFM_PLAT_RNG_H__

#include "tfm_plat_defs.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum tfm_rng_quality_t {
    TFM_RNG_CRYPTOGRAPHICALLY_SECURE,
    TFM_RNG_FAST,
};

/**
 * @brief                        Init TRNG.
 *
 * @return                       TFM_PLAT_ERR_SUCCESS on success, another
 *                               enum tfm_plat_err_t on error.
 */
enum tfm_plat_err_t tfm_rng_init();

/**
 * @brief                        Get random bytes from the TRNG.
 *
 * @note                         This function may take a variable amount of
 *                               time to execute. This function may take a
 *                               considerable amount of time to execute if the
 *                               current TRNG entropy pool is depleted and more
 *                               entropy needs generating.
 *
 * @param[out] buf               Buffer to fill with random bytes.
 * @param[in] length             Size of the buffer.
 * @param[in] quality            The TRNG quality used to generate random data.
 *
 * @return                       TFM_PLAT_ERR_SUCCESS on success, another
 *                               enum tfm_plat_err_t on error.
 */
enum tfm_plat_err_t tfm_plat_rng_get_random(uint8_t* buf, size_t length,
                                            enum tfm_rng_quality_t quality);

/**
 * @brief                        Get a random unsigned integer from the
 *                               TRNG. The value is uniformly distributed
 *                               between 0 and bound - 1.
 *
 * @note                         This function may take a variable amount of
 *                               time to execute.
 *
 * @param[in]  bound             A value N such that 0 <= output < N
 * @param[out] uint              A pointer to the uint32_t to output into.
 * @param[in]  quality           The TRNG quality used to generate random data.
 *
 * @return                       TFM_PLAT_ERR_SUCCESS on success, another
 *                               enum tfm_plat_err_t on error.
 */
enum tfm_plat_err_t tfm_plat_rng_get_random_uint(uint32_t bound, uint32_t *uint,
                                                 enum tfm_rng_quality_t quality);

/**
 * @brief                        Initialize a random permutation of a buffer containing
 *                               integers from 0 to len - 1.
 *
 * @note                         This function may take a variable amount of
 *                               time to execute.
 *
 * @param[out] permutation_buf   The buffer to fill with the random permutation.
 * @param[in]  len               Size of the buffer.
 * @param[in]  quality           The TRNG quality used to generate random data.
 *
 */
void tfm_plat_rng_get_random_permutation(uint8_t *permutation_buf, size_t len,
                                         enum tfm_rng_quality_t quality);


/**
 * @brief                        Uninit the TRNG.
 *
 * @return                       TFM_PLAT_ERR_SUCCESS on success, another
 *                               enum tfm_plat_err_t on error.
 */
enum tfm_plat_err_t tfm_rng_uninit();

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_RNG_H__ */
