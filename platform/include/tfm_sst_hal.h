/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SST_HAL_H__
#define __TFM_SST_HAL_H__

#include <stdint.h>

/**
 * \brief Retrieve the base address and size of the SST flash region.
 *
 * Note that this function should ensure that the values returned do
 * not result in a security compromise.
 *
 * \param[out] base            Base address of SST flash region
 * \param[out] size            Size of SST flash region
 *
 * \return void
 */
void tfm_sst_hal_flash_block(uint32_t *base, size_t *size);

#endif /* __TFM_SST_HAL_H__ */
