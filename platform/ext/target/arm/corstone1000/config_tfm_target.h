/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_TFM_TARGET_H__
#define __CONFIG_TFM_TARGET_H__


/* Size of output buffer in platform service. */
#ifdef  PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#undef  PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#endif
#define PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE    256

/* Disable encryption for Protected Storage partition. */
#ifdef  PS_ENCRYPTION
#undef  PS_ENCRYPTION
#endif
#define PS_ENCRYPTION                          0

/* Disable rollback protection for Protected Storage partition. */
#ifdef  PS_ROLLBACK_PROTECTION
#undef  PS_ROLLBACK_PROTECTION
#endif
#define PS_ROLLBACK_PROTECTION                 0


#endif /* __CONFIG_TFM_TARGET_H__ */
