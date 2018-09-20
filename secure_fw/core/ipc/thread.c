/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdio.h>
#include "pe_v8m.h"
#include "thread.h"
#include "utils.h"

/*
 * Force ZERO in case ZI(bss) clear is missing
 *
 * LIST_HEAD: head of thread list
 */
static struct thrd_ctx *p_thrd_head = NULL;
static struct thrd_ctx *p_runn_head = NULL;
static struct thrd_ctx *p_curr_thrd = NULL;

/* Define Macro to fetch global to support future expansion (PERCPU e.g.) */
#define LIST_HEAD   p_thrd_head
#define RUNN_HEAD   p_runn_head
#define CURTHRD     p_curr_thrd

/* To get next running thread for scheduler */
struct thrd_ctx *thrd_next_thread(void)
{
    struct thrd_ctx *pth = RUNN_HEAD;

    /* First RUNNING thread has highest priority since threads are sorted */
    while (pth && pth->status != THRD_STAT_RUNNING) {
        pth = pth->next;
    }

    return pth;
}

/* To get current thread for caller */
struct thrd_ctx *thrd_curr_thread()
{
    return CURTHRD;
}

/* Insert node into list by descending priority (Highest at head) */
static void insert_by_prior(struct thrd_ctx **head, struct thrd_ctx *node)
{
    if (*head == NULL || THRD_PRIOR_GE(node->prior,(*head)->prior)) {
        node->next = *head;
        *head = node;
    } else {
        struct thrd_ctx *iter = *head;
        while (iter->next && THRD_PRIOR_LT(node->prior, iter->next->prior)) {
            iter = iter->next;
        }
        node->next = iter->next;
        iter->next = node;
    }
}

/*
 * Try to update first running thread as head to reduce enumerate
 * deepth while searching for first running thread.
 */
static void update_running_head(struct thrd_ctx **runn, struct thrd_ctx *node)
{
    if ((node->status == THRD_STAT_RUNNING) &&
        (*runn == NULL || THRD_PRIOR_GE(node->prior, (*runn)->prior))) {
        *runn = node;
    } else {
        *runn = thrd_next_thread();
    }
}

/* Set context members only. No validation here */
void thrd_init(struct thrd_ctx *pth,
               thrd_func_t pfn, void *param,
               uint8_t *sp_base, uint8_t *sp_top)
{
    memset_m(pth, 0, sizeof(*pth));
    pth->prior = THRD_PRIOR_MEDIUM;
    pth->status = THRD_STAT_CREATING;
    pth->pfn = pfn;
    pth->param = param;
    pth->sp_base = sp_base;
    pth->sp_top = sp_top;
}

uint32_t thrd_start(struct thrd_ctx *pth)
{
    /* Validate parameters before really start */
    if ((pth->status != THRD_STAT_CREATING) ||
        (pth->pfn == NULL)                  ||
        (pth->sp_base == NULL)              ||
        (pth->sp_top == NULL)) {
        return THRD_ERR_INVALID_PARAM;
    }

    /*
     * Thread management runs in hanlder mode; set context for thread mode.
     */
    _pe_initialize_context(&pth->pe_ctx,
                           (uint32_t)pth->param, (uint32_t)pth->pfn,
                           (uint32_t)pth->sp_base, (uint32_t)pth->sp_top);

    /* Sort thread with priority */
    insert_by_prior(&LIST_HEAD, pth);

    /* Mark it as RUNNING after insertion */
    thrd_set_status(pth, THRD_STAT_RUNNING);

    return THRD_SUCCESS;
}

uint32_t thrd_set_status(struct thrd_ctx *pth, uint32_t new_status)
{
    uint32_t old_status = pth->status;

    if (new_status < THRD_STAT_INVALID) {
        pth->status = new_status;
        update_running_head(&RUNN_HEAD, pth);
    }

    return old_status;
}

/*
 * TEMP WORKAROUND: Initialize function who called thread module init needs to
 * be returned to be compatible with legacy initialization process. Create an
 * fake IDLE thread to collect initial caller context; which gives chance to
 * schedule back to caller.
 *
 * This WORKAROUND needs to be removed after NSPE container take place.
 */
#define FAKE_IDLE_TAG       0xDEEDDEED
static uint8_t idle_stack[32] __attribute__((aligned(8)));
static struct thrd_ctx     idle_thread;
static struct thrd_ctx *init_idle_thread(struct thrd_ctx *pth)
{
    /*
     * IDLE thread is a running thread with lowest priority;
     * created in Handler mode from priveleged Thread init call.
     * It will get switched out if there are other threads and
     * IDLE's cpu context would be set by context switcher.
     * CPU context set in thrd_start() has no mean.
     */
    thrd_init(pth, (thrd_func_t)FAKE_IDLE_TAG, NULL,
              (uint8_t *)&idle_stack[32], (uint8_t *)idle_stack);
    thrd_priority(pth, THRD_PRIOR_LOWEST);
    thrd_start(pth);
    return pth;
}

/* Scheduler won't happen right now but after core API exits */
void thrd_activate_schedule()
{
    /*
     * Current thread never be NULL unless it is initilizing time;
     * save caller context into IDLE thread (lowest priority).
     * Return back to caller after all thread are blocked later.
     */
    if (CURTHRD == NULL) {
        CURTHRD = init_idle_thread(&idle_thread);
    }

    _pe_trigger_pendsv();
}

/* Remove current thread out of schedulable list */
void thrd_do_exit()
{
    CURTHRD->status = THRD_STAT_DETACH;
    _pe_trigger_pendsv();
}

void thrd_context_switch(struct _pe_context_ext *ctxb,
                         struct thrd_ctx *prev, struct thrd_ctx *next)
{
    /* Store latest exception context into 'prev' thread context */
    memcpy_m(&prev->pe_ctx.ctxb, ctxb, sizeof(*ctxb));
    /* Update excetpion context with 'next' thread's context */
    memcpy_m(ctxb, &next->pe_ctx.ctxb, sizeof(next->pe_ctx.ctxb));
    /* Update current indicator since things changed */
    CURTHRD = next;
}

/*
 * Pass in extended context since it needs to be saved while switching.
 * This function is a reference for pendsv handler. SPM or some other
 * process manager needs to do some sandboxing and isolation; so they
 * should provide some functions to be called in PendSV handler.
 */
void pendsv_do_schedule(struct _pe_context_ext *ctxb)
{
    struct thrd_ctx *pth = thrd_next_thread();

    /* Swith context if another thread ready to run */
    if (pth && pth != CURTHRD) {
        thrd_context_switch(ctxb, CURTHRD, pth);
    }
}

