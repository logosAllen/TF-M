/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_PLATFORM_H__
#define __TFM_HAL_PLATFORM_H__

#include "tfm_hal_defs.h"

/**
 * \brief This function initializes peripherals to all platforms.
 *
 * Contrarily to SystemInit() intended for a high-priority hw initialization
 * (for example clock and power subsystems), and called on a very early boot
 * stage from startup code, this function is called from C code, hence variables
 * and other drivers data are protected from being cleared up by the C library
 * init.
 *
 * \return Returns values as specified by the \ref tfm_hal_status_t
 */
tfm_hal_status_t tfm_hal_init_platform(void);

/**
 * \brief System reset
 */
void tfm_hal_system_reset(void);

#endif /* __TFM_HAL_PLATFORM_H__ */
