/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_TFM_TARGET_H__
#define __CONFIG_TFM_TARGET_H__


/* Use stored NV seed to provide entropy */
#if (CRYPTO_NV_SEED == 1)
#warning "CRYPTO_NV_SEED is redefined to 0."
#undef  CRYPTO_NV_SEED
#endif
#define CRYPTO_NV_SEED                         0

/* Size of output buffer in platform service. */
#ifdef  PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#warning "PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE is redefined to 256."
#undef  PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#endif
#define PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE    256

/* Disable rollback protection for Protected Storage partition. */
#ifdef  PS_ROLLBACK_PROTECTION
#warning "PS_ROLLBACK_PROTECTION is redefined to 0."
#undef  PS_ROLLBACK_PROTECTION
#endif
#define PS_ROLLBACK_PROTECTION                 0


#endif /* __CONFIG_TFM_TARGET_H__ */
