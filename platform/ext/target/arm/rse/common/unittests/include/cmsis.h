/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CMSIS_H__
#define __CMSIS_H__

#include "rse.h"

/*
 * By mocking these macros, we ensure that our unit tests focus on
 * the logic of the code, without being hindered by platform-specific
 * instructions that are not relevant in the testing environment.
 */

#undef __DMB
#define __DMB()

#undef __DSB
#define __DSB()

#undef __ISB
#define __ISB()

#undef __NOP
#define __NOP()

#undef __WFI
#define __WFI()

#undef __COMPILER_BARRIER
#define __COMPILER_BARRIER()

#undef __set_MSPLIM
#define __set_MSPLIM(x)

#undef __set_MSP
#define __set_MSP(x)

#endif  /* __CMSIS_H__ */
