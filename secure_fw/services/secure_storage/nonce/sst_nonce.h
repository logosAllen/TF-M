/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SST_NONCE_H__
#define __SST_NONCE_H__

#include <stdint.h>
#include "tfm_sst_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SST_NONCE_SIZE     16 /* Nonce value size */
#define SST_NONCE_VALID     0
#define SST_NONCE_INVALID  -1

enum sst_nonce_t {
    SST_SRK_NONCE = 0,
    SST_KEY_NONCE,
};

/**
 * \brief Generates a nonce value.
 *
 * \param[in]  n_len  Nonce value length
 * \param[out] nonce  Pointer to store nonce value
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_nonce_generate(uint32_t n_len, uint8_t *nonce);

/**
 * \brief Reads nonce value from flash.
 *
 * \param[in]  n_type Nonce type \ref sst_nonce_t
 * \param[in]  n_len  Nonce value length
 * \param[out] nonce  Pointer to store nonce value
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_nonce_read(enum sst_nonce_t n_type,
                                  uint32_t n_len, uint8_t *nonce);

/**
 * \brief Writes nonce value in flash.
 *
 * \param[in] n_type Nonce type \ref sst_nonce_t
 * \param[in] nonce  Pointer to nonce value
 * \param[in] n_len  Nonce value length
 *
 * \note Nonce value that have all its bytes 0xFF is considered as invalid.
 *
 * \return Returns TFM_SST_ERR_SUCCESS if the nonce value is written correctly.
 *         TFM_SST_ERR_INVALID_NONCE_VALUE is returned if the nonce value is
 *         invalid. Otherwise, returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_nonce_write(enum sst_nonce_t n_type,
                                   uint32_t n_len, const uint8_t *nonce);

/**
 * \brief Validates nonce value.
 *
 * \param[in] nonce  Pointer to nonce value to validate
 * \param[in] n_len  Nonce value length
 *
 * \return Returns SST_NONCE_VALID if the nonce value is valid. Otherwise,
 *         it returns SST_NONCE_INVALID.
 */
int32_t sst_nonce_validate(const uint8_t *nonce, uint32_t n_len);

/**
 * \brief Invalidates the nonce value for the given type.
 *
 * \param[in] n_type Nonce type \ref sst_nonce_t
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
enum psa_sst_err_t sst_nonce_invalidate(enum sst_nonce_t n_type);

#ifdef __cplusplus
}
#endif

#endif /* __SST_NONCE_H__ */

