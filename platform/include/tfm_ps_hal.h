/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PS_HAL_H__
#define __TFM_PS_HAL_H__

#include <stdint.h>

#include "tfm_its_hal.h"

/**
 * \brief Retrieve the filesystem config for PS.
 *
 * Note that this function should ensure that the values returned do
 * not result in a security compromise.
 *
 * \param[out] fs_info      Filesystem config information
 *
 * \return void
 */
void tfm_ps_hal_fs_info(struct flash_fs_info_t *fs_info);

#endif /* __TFM_PS_HAL_H__ */
