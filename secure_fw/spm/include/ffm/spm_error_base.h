/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SPM_ERROR_BASE__
#define __SPM_ERROR_BASE__

/*
 * SPM logs the implementation error code but does not parse it. SPM cares
 * only two status of implementation function: SPM_SUCCESS or not SPM_SUCCESS.
 *
 * SPM_SUCCESS is defined as ZERO. Other error codes MUST not be ZERO, can be
 * defined by performing arithmetic operations on SPM_SUCCESS.
 */
#define SPM_SUCCESS             0

#endif /* __SPM_ERROR_BASE__ */
