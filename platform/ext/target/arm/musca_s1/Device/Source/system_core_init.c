/*
 * Copyright (c) 2009-2021 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file is derivative of CMSIS V5.01 \Device\ARM\ARMCM33\Source\system_ARMCM33.c
 * https://github.com/ARM-software/CMSIS_5/tree/5.0.1
 * Git SHA: 8a1d9d6ee18b143ae5befefa14d89fb5b3f99c75
 */

#include <stdint.h>
#include "system_core_init.h"
#include "platform_description.h"
#include "uart_stdout.h"

/*----------------------------------------------------------------------------
  Define clocks
 *----------------------------------------------------------------------------*/
#define  XTAL            (50000000UL)
#define  SYSTEM_CLOCK    (XTAL)
#define  SYSTEM_REFCLK   (32768UL)

/*----------------------------------------------------------------------------
  Externals
 *----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------
  System Core Clock Variable
 *----------------------------------------------------------------------------*/
uint32_t SystemCoreClock = SYSTEM_CLOCK;
uint32_t PeripheralClock = SYSTEM_CLOCK;
uint32_t RefClock        = SYSTEM_REFCLK;

/*----------------------------------------------------------------------------
  System Core Clock update function
 *----------------------------------------------------------------------------*/
void SystemCoreClockUpdate (void)
{
  SystemCoreClock = SYSTEM_CLOCK;
  PeripheralClock = SYSTEM_CLOCK;
  RefClock        = SYSTEM_REFCLK;
}

/*----------------------------------------------------------------------------
  System initialization function
 *----------------------------------------------------------------------------*/
void SystemInit (void)
{
#if defined (__VTOR_PRESENT) && (__VTOR_PRESENT == 1U)
  extern uint32_t __Vectors;
  SCB->VTOR = (uint32_t) &__Vectors;
#endif

#ifdef UNALIGNED_SUPPORT_DISABLE
  SCB->CCR |= SCB_CCR_UNALIGN_TRP_Msk;
#endif

  SystemCoreClock = SYSTEM_CLOCK;

#if (__FPU_USED == 1)
#if (TFM_SYSTEM_FP >= 1)
  /* Enable FPU */
  SCB->CPACR |= 0xFUL << 20u;
#endif /* TFM_SYSTEM_FP >= 1 */
#endif /* __FPU_USED == 1 */

}

#if defined(__ARMCC_VERSION)
/* Enable FPU before _fp_init() called in __main of NS startup library */
void FpuEnable (void)
{
#if (__FPU_USED == 1)
#if (TFM_SYSTEM_FP_NS >= 1)
  /* Enable FPU */
  SCB->CPACR |= 0xFUL << 20u;
#endif
#endif
}
#endif

int32_t tfm_ns_platform_init (void)
{
  stdio_init();
#if (__FPU_USED == 1)
#if (TFM_SYSTEM_FP_NS >= 1)
#ifdef __GNUC__
  /* Enable FPU */
  SCB->CPACR |= 0xFUL << 20u;
#endif

#ifdef TFM_LAZY_STACK_NS
  /* Enable Lazy stacking */
  FPU->FPCCR |= FPU_FPCCR_LSPEN_Msk;
#else
  /* Disable Lazy stacking */
  FPU->FPCCR &= ~FPU_FPCCR_LSPEN_Msk;
#endif /* TFM_LAZY_STACK_NS */

#endif /* TFM_SYSTEM_FP_NS >= 1 */
#endif /* __FPU_USED == 1 */
  return 0;
}
