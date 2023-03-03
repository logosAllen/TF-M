/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_TFM_TARGET_H__
#define __CONFIG_TFM_TARGET_H__

/* Use stored NV seed to provide entropy */
#undef CRYPTO_NV_SEED
#define CRYPTO_NV_SEED                         0

/* Enable emulated RAM FS for platforms that don't have flash for Internal Trusted Storage partition */
#undef ITS_RAM_FS
#define ITS_RAM_FS                             1

#endif /* __CONFIG_TFM_TARGET_H__ */
