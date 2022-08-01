/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CORE_EXT_H__
#define __CORE_EXT_H__

#include "cmsis.h"

/* Coprocessor Power Control Register Definitions */
#define SCnSCB_CPPWR_SUS11_Pos              23U                                        /*!< CPPWR: SUS11 Position */
#define SCnSCB_CPPWR_SUS11_Msk              (1UL << SCnSCB_CPPWR_SUS11_Pos)            /*!< CPPWR: SUS11 Mask */

#define SCnSCB_CPPWR_SU11_Pos               22U                                        /*!< CPPWR: SU11 Position */
#define SCnSCB_CPPWR_SU11_Msk               (1UL << SCnSCB_CPPWR_SU11_Pos)             /*!< CPPWR: SU11 Mask */

#define SCnSCB_CPPWR_SUS10_Pos              21U                                        /*!< CPPWR: SUS10 Position */
#define SCnSCB_CPPWR_SUS10_Msk              (1UL << SCnSCB_CPPWR_SUS10_Pos)            /*!< CPPWR: SUS10 Mask */

#define SCnSCB_CPPWR_SU10_Pos               20U                                        /*!< CPPWR: SU10 Position */
#define SCnSCB_CPPWR_SU10_Msk               (1UL << SCnSCB_CPPWR_SU10_Pos)             /*!< CPPWR: SU10 Mask */

#define SCB_CPACR_CP10_Pos                  20U                                        /*!< CPACR: CP10 Position */
#define SCB_CPACR_CP10_Msk                  (3U << SCB_CPACR_CP10_Pos)                 /*!< CPACR: CP10 Full Access Mask */

#define SCB_CPACR_CP11_Pos                  22U                                        /*!< CPACR: CP11 Position */
#define SCB_CPACR_CP11_Msk                  (3U << SCB_CPACR_CP11_Pos)                 /*!< CPACR: CP11 Full Access Mask */

/*
 * Enable SPE privileged and unprivileged access to the FP Extension.
 * Note: On Armv8-M, if Non-secure access to the FPU is needed, Secure
 * access to the FPU must be enabled first in order to avoid No Coprocessor
 * (NOCP) usage fault when a Non-secure to Secure service call is
 * interrupted while CONTROL.FPCA=1 is set by Non-secure. This is needed
 * even if SPE will not use the FPU directly.
 */
#define ENABLE_CP10_CP11                    (SCB->CPACR |= SCB_CPACR_CP10_Msk \
                                                           | SCB_CPACR_CP11_Msk)

void FPUInit(void);

#endif /* __CORE_EXT_H__ */
