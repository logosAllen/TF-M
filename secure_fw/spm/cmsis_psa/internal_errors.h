/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __INTERNAL_ERRORS_H__
#define __INTERNAL_ERRORS_H__

#include <stdint.h>
#include <ffm/spm_error_base.h>

/* Implementation internal error codes. SPM_SUCCESS == 0. */
#define SPM_ERROR_BAD_PARAMETERS   ((int32_t)(SPM_SUCCESS) - 1)
#define SPM_ERROR_SHORT_BUFFER     ((int32_t)(SPM_SUCCESS) - 2)
#define SPM_ERROR_VERSION          ((int32_t)(SPM_SUCCESS) - 3)
#define SPM_ERROR_MEMORY_CHECK     ((int32_t)(SPM_SUCCESS) - 4)
#define SPM_ERROR_GENERIC          ((int32_t)(SPM_SUCCESS) - 5)

#endif /* __INTERNAL_ERRORS_H__ */
