/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SPM_ERROR_BASE__
#define __SPM_ERROR_BASE__

#include <stdint.h>

/*
 * SPM logs the implementation error code but does not parse it. SPM cares
 * only two status of implementation function: SPM_SUCCESS or not SPM_SUCCESS.
 *
 * Here is the implementation error code expansion base - ZERO. Expanded error
 * codes can't reference ZERO directly, as this value is reserved for
 * SPM_SUCCESS. Do arithmetic operations on this value to expand.
 */
#define SPM_ERROR_BASE_ZERO             0

/* The success value */
#define SPM_SUCCESS                     ((int32_t)SPM_ERROR_BASE_ZERO)

#endif /* __SPM_ERROR_BASE__ */
