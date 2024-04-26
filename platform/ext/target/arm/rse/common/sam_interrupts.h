/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SAM_INTERRUPTS_H__
#define __SAM_INTERRUPTS_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void NMI_Handler(void);
void SAM_Critical_Sec_Fault_S_Handler(void);
void SAM_Sec_Fault_S_Handler(void);
void SRAM_TRAM_ECC_Err_S_Handler(void);
void SRAM_ECC_Partial_Write_S_Handler(void);

#ifdef __cplusplus
}
#endif

#endif /* __SAM_INTERRUPTS_H__ */
