/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "psa/config_impl.h"

#ifdef ACC_STACK_SIZE
#define NS_AGNET_SP_STACK_SIZE                          ACC_STACK_SIZE
#else
#define NS_AGNET_SP_STACK_SIZE                          (0x0200)
#endif
