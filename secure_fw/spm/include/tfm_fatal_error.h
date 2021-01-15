/*
 * Copyright (c) 2021, Nordic Semiconductor ASA. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __TFM_FATAL_ERROR_H__
#define __TFM_FATAL_ERROR_H__

#include <inttypes.h>
#include <stdbool.h>

#if defined(__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3U)
#define TRUSTZONE_PRESENT
#elif defined(__ARM_FEATURE_CMSE)
#error This file can only be used in secure code
#endif

#if defined(__ARM_ARCH_8_1M_MAIN__) || defined(__ARM_ARCH_8M_MAIN__) \
    || defined(__ARM_ARCH_7M__) || defined(__ARM_ARCH_7EM__)
#define FAULT_STATUS_PRESENT
#endif

/* Exposing the variables so they can easily be accessed from a debugger. */
extern uint32_t EXC_RETURN; /* EXC_RETURN value in LR. */
extern uint32_t MSP; /* (Secure) MSP. */
extern uint32_t PSP; /* (Secure) PSP. */
extern uint32_t *EXC_FRAME; /* Exception frame on stack. */
extern uint32_t xPSR; /* Program Status Registers. */

#ifdef FAULT_STATUS_PRESENT
extern uint32_t CFSR; /* Configurable Fault Status Register. */
extern uint32_t HFSR; /* Hard Fault Status Register. */
extern uint32_t BFAR; /* Bus Fault address register. */
extern uint32_t BFARVALID; /* Whether BFAR contains a valid address. */
extern uint32_t MMFAR; /* MemManage Fault address register. */
extern uint32_t MMARVALID; /* Whether MMFAR contains a valid address. */
#ifdef TRUSTZONE_PRESENT
extern uint32_t SFSR; /* SecureFault Status Register. */
extern uint32_t SFAR; /* SecureFault Address Register. */
extern uint32_t SFARVALID; /* Whether SFAR contains a valid address. */
#endif
#endif

/* Store context for an exception. Call ERROR() instead of calling this
 * directly.
 */
void store_context(uint32_t LR_in, uint32_t MSP_in, uint32_t PSP_in);

/* Collect and store context for an exception. Must be called first in the naked
 * exception handler. Call ERROR() instead of calling this directly.
 */
#define STORE_CONTEXT()       \
    "MOV     r0, lr\n"        \
    "MRS     r1, MSP\n"       \
    "MRS     r2, PSP\n"       \
    "BL      store_context\n"

/* Print the stored exception context. Call ERROR() instead of calling this
 * directly.
 */
void print_error_context(bool stack_error);

/* Print the error intro and the exception context. Call ERROR() instead of
 * calling this directly.
 */
void print_error(uint32_t error_type);

/* Arguments to ERROR() */
#define ERR_TYPE_SECUREFAULT 0
#define ERR_TYPE_HARDFAULT   1
#define ERR_TYPE_MEMFAULT    2
#define ERR_TYPE_BUSFAULT    3
#define ERR_TYPE_USAGEFAULT  4

/* Helper macro to call print_error() with assembly code (required in naked
 * functions). Call ERROR() instead of calling this directly.
 */
#define PRINT_EXCEPTION_INFO(error_type) \
    "MOVS    r0, #" #error_type "\n"     \
    "BL      print_error\n"              \

/* Store context for an exception, and print an error message with the context.
 *
 * @param[in]  error_type  One of the ERR_TYPE_* values defined above. Any other
 *                         value will result in printing "Unknown".
 */
#define EXCEPTION_INFO(error_type)               \
    __ASM volatile(                              \
    STORE_CONTEXT() /* Must be called first. */  \
    PRINT_EXCEPTION_INFO(error_type)             \
    )

#endif /* __TFM_FATAL_ERROR_H__ */
