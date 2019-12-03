/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include "tfm_arch.h"
#include "tfm_thread.h"
#include "tfm_utils.h"
#include "tfm_memory_utils.h"
#include "core/tfm_core_svc.h"
#include "spm_api.h"
#include "tfm_core_utils.h"

/* Force ZERO in case ZI(bss) clear is missing */
static struct tfm_thrd_ctx *p_idle_head = NULL;
static struct tfm_thrd_ctx *p_runn_head = NULL;
static struct tfm_thrd_ctx *p_curr_thrd = NULL;

/* Define Macro to fetch global to support future expansion (PERCPU e.g.) */
#define IDLE_HEAD   p_idle_head
#define RUNN_HEAD   p_runn_head
#define CURR_THRD   p_curr_thrd

static struct tfm_thrd_ctx *find_next_running_thread(struct tfm_thrd_ctx *pth)
{
    return pth;
}

/* To get next running thread for scheduler */
struct tfm_thrd_ctx *tfm_thrd_next_thread(void)
{
    /*
     * First RUNNING thread has highest priority since threads are sorted with
     * priority.
     */
    return find_next_running_thread(RUNN_HEAD);
}

/* To get current thread for caller */
struct tfm_thrd_ctx *tfm_thrd_curr_thread()
{
    return CURR_THRD;
}

/* Insert a new thread into running list by descending priority
 * (Highest at head)
 */
static void insert_runn_by_prior(struct tfm_thrd_ctx **head,
                                 struct tfm_thrd_ctx *node)
{
    struct tfm_thrd_ctx *iter = *head;

    if (*head == NULL) {
        *head = node;
    } else if (node->weighted_prior <= (*head)->weighted_prior) {
        node->next = *head;
        (*head)->prev = node;
        *head = node;
    } else {
        while (iter->next &&
               (node->weighted_prior > iter->next->weighted_prior)) {
            iter = iter->next;
        }
        node->next = iter->next;
        iter->next->prev = node;
        iter->next = node;
        node->prev = iter;
    }
}

/* Insert a new thread into idle list */
static void insert_idle_by_prior(struct tfm_thrd_ctx **head,
                                 struct tfm_thrd_ctx *node)
{
    node->next = *head;
    (*head)->prev = node;
    *head = node;
}

/* Remove the thread from the list */
static void remove_thrd(struct tfm_thrd_ctx **head, struct tfm_thrd_ctx *node)
{
    if (*head == NULL || node == NULL) {
        return;
    }

    if (*head == node) {
        *head = node->next;
        (*head)->prev = NULL;
        node->next = NULL;
        node->prev = NULL;
        return;
    }

    if (node->next == NULL && node->prev != NULL) {
        node->prev->next = NULL;
        node->prev = NULL;
    } else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->next = NULL;
        node->prev = NULL;
    }
}

/* Set context members only. No validation here */
void tfm_thrd_init(struct tfm_thrd_ctx *pth,
                   tfm_thrd_func_t pfn, void *param,
                   uintptr_t sp_btm, uintptr_t sp_top)
{
    pth->prior = THRD_PRIOR_MEDIUM * BASE_WEIGHTED + THRD_BASE_PRIOR_START;
    pth->weighted_prior = pth->prior;
    pth->status = THRD_STAT_CREATING;
    pth->pfn = pfn;
    pth->param = param;
    pth->sp_btm = sp_btm;
    pth->sp_top = sp_top;
}

__attribute__((section("SFN")))
static void exit_zone(void)
{
    tfm_thrd_exit();
}

static void tfm_thrd_initialize_context(struct tfm_state_context *ctx,
                                        void *param, uintptr_t pfn,
                                        uintptr_t sp_btm, uintptr_t sp_top)
{
    /*
     * For security consideration, set unused registers into ZERO;
     * and only necessary registers are set here.
     */
    struct tfm_state_context_t *p_ctxa =
                            (struct tfm_state_context_t *)sp_btm;

    /*
     * Shift back SP to leave space for holding base context
     * since thread is kicked off through exception return.
     */
    p_ctxa--;

    /* Basic context is considerate at thread start.*/
    tfm_core_util_memset(p_ctxa, 0, sizeof(*p_ctxa));
    p_ctxa->r0 = (uint32_t)param;
    p_ctxa->ra = (uint32_t)pfn;
    p_ctxa->lr = (uint32_t)exit_zone;
    p_ctxa->xpsr = XPSR_T32;

    tfm_core_util_memset(ctx, 0, sizeof(*ctx));

    tfm_arch_initialize_ctx_ext(&ctx->ctxb, (uint32_t)p_ctxa, (uint32_t)sp_top);
}

uint32_t tfm_thrd_start(struct tfm_thrd_ctx *pth)
{
    /* Validate parameters before really start */
    if ((pth->status != THRD_STAT_CREATING) ||
        (pth->pfn == NULL)                  ||
        (pth->sp_btm == 0)              ||
        (pth->sp_top == 0)) {
        return THRD_ERR_INVALID_PARAM;
    }

    /* Thread management runs in handler mode; set context for thread mode. */
    tfm_thrd_initialize_context(&pth->state_ctx,
                                pth->param, (uintptr_t)pth->pfn,
                                pth->sp_btm, pth->sp_top);

    tfm_thrd_set_status(pth, THRD_STAT_RUNNING);

    return THRD_SUCCESS;
}

void tfm_thrd_set_status(struct tfm_thrd_ctx *pth, uint32_t new_status)
{
    TFM_ASSERT(pth != NULL && new_status < THRD_STAT_INVALID);

    if (pth->status == new_status && new_status != THRD_STAT_RUNNING) {
        return;
    } else {
        if (pth->status == THRD_STAT_RUNNING) {
            remove_thrd(&RUNN_HEAD, pth);
        } else {
            remove_thrd(&IDLE_HEAD, pth);
        }

        pth->status = new_status;
        if (pth->status == THRD_STAT_RUNNING) {
            insert_runn_by_prior(&RUNN_HEAD, pth);
        } else {
            insert_idle_by_prior(&IDLE_HEAD, pth);
        }
    }
}

/* Scheduling won't happen immediately but after the exception returns */
void tfm_thrd_activate_schedule(void)
{
    tfm_arch_trigger_pendsv();
}

void tfm_thrd_start_scheduler(struct tfm_thrd_ctx *pth)
{
    /*
     * There is no selected thread before scheduler start, assign
     * a caller provided thread as current thread. This function
     * should get called only ONCE; further calling triggers assert.
     */
    TFM_ASSERT(CURR_THRD == NULL);
    TFM_ASSERT(pth != NULL);

    CURR_THRD = pth;
    tfm_thrd_activate_schedule();
}

/* Remove current thread out of the schedulable list */
void tfm_svcall_thrd_exit(void)
{
    CURR_THRD->status = THRD_STAT_DETACH;
    tfm_arch_trigger_pendsv();
}

__attribute__((section("SFN")))
void tfm_thrd_exit(void)
{
    SVC(TFM_SVC_EXIT_THRD);
    while (1) {
        ;
    }
}

void tfm_thrd_context_switch(struct tfm_state_context_ext *ctxb,
                             struct tfm_thrd_ctx *prev,
                             struct tfm_thrd_ctx *next)
{
    TFM_ASSERT(prev != NULL);
    TFM_ASSERT(next != NULL);

    /*
     * First, update latest context into the current thread context.
     * Then, update background context with next thread's context.
     */
    tfm_core_util_memcpy(&prev->state_ctx.ctxb, ctxb, sizeof(*ctxb));
    tfm_core_util_memcpy(ctxb, &next->state_ctx.ctxb,
                         sizeof(next->state_ctx.ctxb));

    /* Update current thread indicator */
    CURR_THRD = next;
}
