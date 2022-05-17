/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PLATFORM_INTERFACE_H__
#define __PLATFORM_INTERFACE_H__

#include "fih.h"

/* System level init for SPM boot functionality */
fih_int platform_init_system(void);

#endif /* __PLATFORM_INTERFACE_H__ */
