/*
 * Copyright (c) 2022-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_TFM_TARGET_H__
#define __CONFIG_TFM_TARGET_H__

/* Use stored NV seed to provide entropy */
#undef CRYPTO_NV_SEED
#define CRYPTO_NV_SEED                         0

/* Use external RNG to provide entropy */
#define CRYPTO_EXT_RNG                         1

/* The default values increased to accomodate the RSA-2048
 * test in the Mbed TLS case, overflows the available RAM
 * for the Secure world, so reduce it to be able to fit in
 * 63 KB of total RAM
 */
#define CRYPTO_ENGINE_BUF_SIZE 0x2950

#endif /* __CONFIG_TFM_TARGET_H__ */
