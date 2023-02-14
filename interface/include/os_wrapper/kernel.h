/*
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __OS_WRAPPER_KERNEL_H__
#define __OS_WRAPPER_KERNEL_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#include "os_wrapper/common.h"

/**
 * \brief Returns value that indicates whether this function was called before
 * RTOS kernel was launched.
 *
 * \return true if function was called before RTOS kernel was launched.
 *         false if function was called after RTOS kernel was launched.
 */
bool os_wrapper_is_pre_kernel(void);

#ifdef __cplusplus
}
#endif

#endif /* __OS_WRAPPER_KERNEL_H__ */
