/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_PLAT_CRYPTO_NV_SEED_H__
#define __TFM_PLAT_CRYPTO_NV_SEED_H__

#if defined(MBEDTLS_ENTROPY_NV_SEED) && defined(MBEDTLS_PLATFORM_NV_SEED_ALT)
/**
 * \brief Read Seed from NV storage.
 *
 * \param[out] buf        Buffer to store the seed
 * \param[in]  buf_len    Buffer length to read
 *
 * \return Return 0 on success, or an error on failure.
 */
int tfm_plat_crypto_nv_seed_read(unsigned char *buf, size_t buf_len);

/**
 * \brief Write Seed to NV storage.
 *
 * \param[in]  buf        Buffer storing the seed
 * \param[in]  buf_len    Buffer length to write
 *
 * \return Return 0 on success, or an error on failure.
 */
int tfm_plat_crypto_nv_seed_write(unsigned char *buf, size_t buf_len);

/**
 * \brief   Create seed file.
 *
 * \return Return values as described in \ref psa_status_t.
 */
psa_status_t tfm_plat_crypto_create_entropy_seed_file(void);
#endif

#endif /* __TFM_PLAT_CRYPTO_NV_SEED_H__ */
