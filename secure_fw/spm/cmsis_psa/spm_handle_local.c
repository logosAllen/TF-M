/*
 * Copyright (c) 2018-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "compiler_ext_defs.h"
#include "internal_status_code.h"
#include "spm.h"

/*********************** Connection handle conversion APIs *******************/
#define CONVERSION_FACTOR_BITOFFSET    3
#define CONVERSION_FACTOR_VALUE        (1 << CONVERSION_FACTOR_BITOFFSET)
/* Set 32 as the maximum */
#define CONVERSION_FACTOR_VALUE_MAX    0x20

#if CONVERSION_FACTOR_VALUE > CONVERSION_FACTOR_VALUE_MAX
#error "CONVERSION FACTOR OUT OF RANGE"
#endif

static uint32_t loop_index;
static uintptr_t handle_offset;

#if defined(__ARM_ARCH_6M__) || defined(__ARM_ARCH_7M__) || defined(__ARM_ARCH_7EM__)
static uint32_t stack_top;
extern const uint8_t ns_agent_tz_stack[];

static inline void *arch_reserve_on_stack_top(size_t size)
{
    void *p = (void *)stack_top;

    stack_top += size;

    return (void *)p;
}

static inline void arch_free_on_stack_top(size_t size)
{
    stack_top -= size;
}

psa_status_t spm_init_connection_pool(void)
{
    stack_top = (uint32_t)ns_agent_tz_stack;
    handle_offset = stack_top;
    return PSA_SUCCESS;
}

#else /* __ARM_ARCH_6M__ || __ARM_ARCH_7M__ || __ARM_ARCH_7EM__ */
__naked static inline void *arch_reserve_on_stack_top(size_t size)
{
    __asm volatile(
        "mrs     r1,     PSPLIM \n"
        "add     r0,     r1     \n"
        "msr     PSPLIM, r0     \n"
        "mov     r0,     r1     \n"
        "bx      lr             \n"
    );
}

__naked static inline void arch_free_on_stack_top(size_t size)
{
    __asm volatile(
        "mrs     r1,     PSPLIM \n"
        "sub     r1,     r0     \n"
        "msr     PSPLIM, r1     \n"
        "bx      lr             \n"
    );
}

psa_status_t spm_init_connection_pool(void)
{
    __asm volatile("mrs    %0, PSPLIM"::"r" (handle_offset));

    return PSA_SUCCESS;
}
#endif /* __ARM_ARCH_6M__ || __ARM_ARCH_7M__ || __ARM_ARCH_7EM__ */

/*
 * A handle instance psa_handle_t allocated inside SPM is actually a memory
 * address among the handle pool. Return this handle to the client directly
 * exposes information of secure memory address. In this case, converting the
 * handle into another value does not represent the memory address to avoid
 * exposing secure memory directly to clients.
 *
 * This function converts the handle instance into another value by scaling the
 * handle in stack offset, the converted value is named as a user handle.
 *
 * The formula:
 *  handle =      (p_connection - handle_offset) * CONVERSION_FACTOR_VALUE +
 *                CLIENT_HANDLE_VALUE_MIN + loop_index
 * where:
 *  CONVERSION_FACTOR_VALUE = 1 << CONVERSION_FACTOR_BITOFFSET, and should not
 *  exceed CONVERSION_FACTOR_VALUE_MAX.
 *
 *  p_connection    in RANGE[NS_AGENT_STACK_START, PSP]
 *  handle          in RANGE[CLIENT_HANDLE_VALUE_MIN, 0x3FFFFFFF]
 *  loop_index      in RANGE[0, CONVERSION_FACTOR_VALUE - 1]
 *
 *  note:
 *  loop_index is used to promise same handle instance is converted into
 *  different user handles in short time.
 */
psa_handle_t connection_to_handle(struct connection_t *p_connection)
{
    psa_handle_t handle;

    loop_index = (loop_index + 1) % CONVERSION_FACTOR_VALUE;
    handle = (psa_handle_t)((((uintptr_t)p_connection -
                  handle_offset) << CONVERSION_FACTOR_BITOFFSET) +
                  CLIENT_HANDLE_VALUE_MIN + loop_index);

    return handle;
}

/*
 * This function converts a user handle into a corresponded handle instance.
 * The converted value is validated before returning, an invalid handle instance
 * is returned as NULL.
 *
 * The formula:
 *  p_connection =    ((handle - CLIENT_HANDLE_VALUE_MIN) /
 *                    CONVERSION_FACTOR_VALUE) + handle_offset
 * where:
 *  CONVERSION_FACTOR_VALUE = 1 << CONVERSION_FACTOR_BITOFFSET, and should not
 *  exceed CONVERSION_FACTOR_VALUE_MAX.
 *
 *  p_connection    in RANGE[NS_AGENT_STACK_START, PSP]
 *  handle          in RANGE[CLIENT_HANDLE_VALUE_MIN, 0x3FFFFFFF]
 *  loop_index      in RANGE[0, CONVERSION_FACTOR_VALUE - 1]
 */
struct connection_t *handle_to_connection(psa_handle_t handle)
{
    struct connection_t *p_connection;

    if (handle == PSA_NULL_HANDLE) {
        return NULL;
    }

    p_connection = (struct connection_t *)((((uintptr_t)handle -
                    CLIENT_HANDLE_VALUE_MIN) >> CONVERSION_FACTOR_BITOFFSET) +
                    handle_offset);

    return p_connection;
}

/* Service handle management functions */
struct connection_t *spm_allocate_connection(void)
{
    struct connection_t *static_handle;

    static_handle = (struct connection_t *)arch_reserve_on_stack_top(sizeof(struct connection_t));

    if (!static_handle) {
        return NULL;
    }

    spm_memset(static_handle, 0, sizeof(*static_handle));

    static_handle->status = TFM_HANDLE_STATUS_IDLE;

    return static_handle;
}

psa_status_t spm_validate_connection(const struct connection_t *handle)
{
    /* Check the handle address is valid */
    if ((uintptr_t)handle < handle_offset || (uintptr_t)handle > __get_PSP()) {
        return SPM_ERROR_GENERIC;
    }

    return PSA_SUCCESS;
}

void spm_free_connection(struct connection_t *p_connection)
{
    arch_free_on_stack_top(sizeof(struct connection_t));
    p_connection = NULL;
}
