/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CORE_ERROR_BASE__
#define __CORE_ERROR_BASE__

/*
 * Here defines the error base for TF-M CORE. SPM would compare the CORE
 * function return value with 'CORE_SUCCESS' to check if it succeeds or not.
 * The actual error code of CORE may be logged but not parsed in SPM common
 * logic, so the actual error definition is decided by CORE.
 */
#define CORE_SUCCESS           0

#endif /* __CORE_ERROR_BASE__ */
