/*
 * Copyright (c) 2025, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_LOG_H__
#define __CC3XX_LOG_H__

#ifdef CC3XX_LOG_USE_STDIO
#include <stdio.h>
#else /* CC3XX_LOG_USE_STDIO */
#include "tfm_log.h"
#endif /* CC3XX_LOG_USE_STDIO */

#ifdef CC3XX_LOG_USE_NONE
#define CC3XX_INFO(...)
#elif CC3XX_LOG_USE_STDIO
#define CC3XX_INFO(...) printf(__VA_ARGS__)
#else /* CC3XX_LOG_USE_STDIO */
#define CC3XX_INFO(...) INFO(__VA_ARGS__)
#endif /* CC3XX_LOG_USE_STDIO */

#endif /* __CC3XX_LOG_H__ */
