/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_spm_hal.h"
#include "tfm_nspm.h"
#ifndef TFM_PSA_API
#include "tfm_arch.h"
#include "arch.h"
#else
#include "compiler_ext_defs.h"
#endif
#include "tfm_ns_ctx.h"
#include "tfm_ns_client_ext.h"

#define DEFAULT_NS_CLIENT_ID ((int32_t)-1)

int32_t tfm_nspm_get_current_client_id(void)
{
#ifdef TFM_NS_MANAGE_NSID
    struct tfm_ns_ctx_t * active_ns_ctx;
    active_ns_ctx = get_active_ns_ctx();
    if ((active_ns_ctx != INVALID_NS_CONTEXT) && (active_ns_ctx->nsid < 0)) {
        return active_ns_ctx->nsid;
    } else {
        return TFM_INVALID_NS_CLIENT_ID;
    }
#else
    return DEFAULT_NS_CLIENT_ID;
#endif
}

#ifdef TFM_PSA_API
/*
 * 'r0' impliedly holds the address of non-secure entry,
 * given during non-secure partition initialization.
 */
__section("SFN") __naked
void tfm_nspm_thread_entry(void)
{
    __ASM volatile(
#ifndef __ICCARM__
        ".syntax unified         \n"
#endif
        "mov      r4, r0         \n"
        "movs     r2, #1         \n" /* Clear Bit[0] for S to NS transition */
        "bics     r4, r2         \n"
        "mov      r0, r4         \n"
        "mov      r1, r4         \n"
        "mov      r2, r4         \n"
        "mov      r3, r4         \n"
        "mov      r5, r4         \n"
        "mov      r6, r4         \n"
        "mov      r7, r4         \n"
        "mov      r8, r4         \n"
        "mov      r9, r4         \n"
        "mov      r10, r4        \n"
        "mov      r11, r4        \n"
        "mov      r12, r4        \n"
        "bxns     r0             \n"
    );
}
#endif

void configure_ns_code(void)
{
    /* SCB_NS.VTOR points to the Non-secure vector table base address */
    SCB_NS->VTOR = tfm_spm_hal_get_ns_VTOR();

    /* Setups Main stack pointer of the non-secure code */
    uint32_t ns_msp = tfm_spm_hal_get_ns_MSP();

    __TZ_set_MSP_NS(ns_msp);

#ifndef TFM_PSA_API
    /* Get the address of non-secure code entry point to jump there */
    uint32_t entry_ptr = tfm_spm_hal_get_ns_entry_point();

    /* Clears LSB of the function address to indicate the function-call
     * will perform the switch from secure to non-secure
     */
    ns_entry = (nsfptr_t)cmse_nsfptr_create(entry_ptr);
#endif
}

void tfm_nspm_ctx_init(void)
{
#ifdef TFM_NS_MANAGE_NSID
    if (!init_ns_ctx()) {
        tfm_core_panic();
    }
#endif
}
