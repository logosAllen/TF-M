/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "thread.h"
#include "tfm_arch.h"
#include "load/partition_defs.h"

/* sizeof(state context + addtional state context + stack seal) = 80bytes.
 * In debug mode, registers may be pushed at the start of tfm_idle_thread, so
 * reserve 8 bytes for that.
 * Define the stack as uint64_t to make stack base and stack size 8 bytes
 * aligned.
 */
#define IDLE_SP_STACK_SIZE_DW 0xB

uint64_t idle_sp_stack[IDLE_SP_STACK_SIZE_DW];
struct context_ctrl_t idle_thread_ctx_ctrl = {
    .sp = (uint32_t)idle_sp_stack + sizeof(idle_sp_stack),
    .sp_limit = (uint32_t)idle_sp_stack,
    .sp_base = (uint32_t)idle_sp_stack + sizeof(idle_sp_stack),
    .exc_ret = 0,
    .cross_frame = 0,
    .retcode_status = CROSS_RETCODE_EMPTY,
    /* privileged. */
    .boundary = 2
};

struct thread_t idle_thread = {
    .priority = PARTITION_PRI_LOWEST,
    .state = THRD_STATE_CREATING,
    .flags = 0,
    .p_context_ctrl = &idle_thread_ctx_ctrl,
    .next = NULL,
};

void tfm_idle_thread(void)
{
    while (1) {
        __WFI();
    }
}
