/*
 * Copyright (c) 2021, Nordic Semiconductor ASA. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <inttypes.h>

/* Exposing the variables so they can easily be accessed from a debugger. */
extern uint32_t EXC_RETURN; /* EXC_RETURN value in LR. */
extern uint32_t MSP_S; /* Secure MSP. */
extern uint32_t PSP_S; /* Secure PSP. */
extern uint32_t MSP_NS; /* Non-secure MSP. */
extern uint32_t PSP_NS; /* Non-secure PSP. */
extern uint32_t SPSEL; /* Whether the exception frame is on the PSP. */
extern uint32_t MODE; /* Whether the interrupt comes from thread mode. */
extern uint32_t S_STK; /* Whether the exception frame is on a secure stack. */
extern uint32_t *EXC_FRAME; /* Exception frame on stack. */
extern uint32_t SOURCE_LR; /* Link Register value when the error happened. */
extern uint32_t SOURCE_PC; /* Program Counter value when the error happened. */
extern uint32_t CFSR; /* Configurable Fault Status Register. */
extern uint32_t BFAR; /* Bus Fault address register. */
extern uint32_t BFARVALID; /* Whether BFAR contains a valid address. */
extern uint32_t MMFAR; /* MemManage Fault address register. */
extern uint32_t MMARVALID; /* Whether MMFAR contains a valid address */


/* Store context for an exception. Call ERROR() instead of calling this
 * directly.
 */
void store_context(uint32_t LR_in, uint32_t MSP_in, uint32_t PSP_in);

/* Collect and store context for an exception. Must be called first in the naked
 * exception handler. Call ERROR() instead of calling this directly.
 */
#define STORE_CONTEXT()                          \
    __ASM volatile(                              \
    "MOV     r0, lr                         \n"  \
    "MRS     r1, MSP                        \n"  \
    "MRS     r2, PSP                        \n"  \
    "BL      store_context                  \n"  \
    )

/* Print the stored exception context. Call ERROR() instead of calling this
 * directly.
 */
void print_error_context(void);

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
#define PRINT_ERROR(error_type) \
    __ASM volatile(                              \
    "MOV     r0, " #error_type "            \n"  \
    "BL      print_error                    \n"  \
    )

/* Store context for an exception, and print an error message with the context.
 *
 * @param[in]  error_type  One of the ERR_TYPE_* values defined above. Any other
 *                         value will result in printing "Unknown".
 */
#define ERROR(error_type) \
    STORE_CONTEXT(); /* Must be called first to correctly record all values. */ \
    PRINT_ERROR(error_type);
