/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __MBEDTLS_AN521_CONF_H__
#define __MBEDTLS_AN521_CONF_H__

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#undef MBEDTLS_TEST_NULL_ENTROPY
#undef MBEDTLS_PLATFORM_NO_STD_FUNCTIONS
#undef MBEDTLS_NO_DEFAULT_ENTROPY_SOURCES

#define MBEDTLS_ENTROPY_NV_SEED
#define MBEDTLS_PLATFORM_NV_SEED_ALT
#ifndef MBEDTLS_PLATFORM_NV_SEED_READ
#define MBEDTLS_PLATFORM_NV_SEED_READ  tfm_plat_crypto_nv_seed_read
#endif
#ifndef MBEDTLS_PLATFORM_NV_SEED_WRITE
#define MBEDTLS_PLATFORM_NV_SEED_WRITE tfm_plat_crypto_nv_seed_write
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __MBEDTLS_AN521_CONF_H__ */
