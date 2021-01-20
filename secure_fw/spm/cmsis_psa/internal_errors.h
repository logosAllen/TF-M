/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __INTERNAL_ERRORS_H__
#define __INTERNAL_ERRORS_H__

#include <ffm/impl_error_base.h>

/* Implementation internal error codes */
#define IMPL_ERROR_BAD_PARAMETERS        ((IMPL_SUCCESS) - 1)
#define IMPL_ERROR_SHORT_BUFFER          ((IMPL_SUCCESS) - 2)
#define IMPL_ERROR_VERSION               ((IMPL_SUCCESS) - 3)
#define IMPL_ERROR_MEMORY_CHECK          ((IMPL_SUCCESS) - 4)
#define IMPL_ERROR_GENERIC               ((IMPL_SUCCESS) - 5)

#endif /* __TFM_INTERNAL_ERRORS_H__ */
