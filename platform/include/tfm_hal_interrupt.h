/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_INTERRUPT_H__
#define __TFM_HAL_INTERRUPT_H__

#include <stdbool.h>
#include <stdint.h>
#include "tfm_hal_defs.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief  Enables an interrupt from the Interrupt Controller of the platform
 *
 * \param[in]   irq_num   the interrupt to be enabled with a number
 *
 * \return  TFM_HAL_ERROR_INVALID_INPUT - the irq_num is not invalid.
 *          TFM_HAL_ERROR_GENERIC - failed to enable the interrupt.
 *          TFM_HAL_SUCCESS - the interrupt is enabled.
 */
enum tfm_hal_status_t tfm_hal_irq_enable(uint32_t irq_num);

/**
 * \brief  Disables an interrupt from the Interrupt Controller of the platform
 *
 * \param[in]   irq_num   the interrupt to be disabled with a number
 *
 * \return  TFM_HAL_ERROR_INVALID_INPUT - the irq_num is not invalid.
 *          TFM_HAL_ERROR_GENERIC - failed to disable the interrupt.
 *          TFM_HAL_SUCCESS - the interrupt is disable.
 */
enum tfm_hal_status_t tfm_hal_irq_disable(uint32_t irq_num);

/**
 * \brief  Queries the enable status of an interrupt.
 *
 * \param[in] irq_num   the interrupt to be queried with a number
 *
 * \return  0 - the interrupt is disabled.
 *          1 - the interrupt is enabled.
 *          Any other values - an error occured.
 */
uint32_t tfm_hal_irq_is_enabled(uint32_t irq_num);

/**
 * \brief  Clears an active and pending interrupt.
 *
 * \param[in] irq_num   the interrupt to be cleared with a number
 *
 * \return  TFM_HAL_ERROR_INVALID_INPUT - the irq_num is not invalid.
 *          TFM_HAL_ERROR_GENERIC - failed to clear the pending interrupt.
 *          TFM_HAL_SUCCESS - the pending interrupt is cleared.
 */
enum tfm_hal_status_t tfm_hal_irq_clear_pending(uint32_t irq_num);

/**
 * \brief  Masks an interrupt
 *
 * \param[in] irq_num   the interrupt to be masked with a number
 *
 * \return  TFM_HAL_ERROR_INVALID_INPUT - the irq_num is not invalid.
 *          TFM_HAL_ERROR_GENERIC - failed to mask interrupt.
 *          TFM_HAL_SUCCESS - the interrupt is masked.
 */
enum tfm_hal_status_t tfm_hal_irq_mask(uint32_t irq_num);

/**
 * \brief  Unmasks an interrupt
 *
 * \param[in] irq_num   the interrupt to be unmasked with a number
 *
 * \return  TFM_HAL_ERROR_INVALID_INPUT - the irq_num is not invalid.
 *          TFM_HAL_ERROR_GENERIC - failed to unmask the interrupt.
 *          TFM_HAL_SUCCESS - the interrupt is unmasked.
 */
enum tfm_hal_status_t tfm_hal_irq_unmask(uint32_t irq_num);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_INTERRUPT_H__ */
