/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_THREAD_H__
#define __TFM_THREAD_H__

#include "tfm_arch_v8m.h"
#include "cmsis_compiler.h"

/* Status code */
#define TFM_THRD_STAT_CREATING        0
#define TFM_THRD_STAT_RUNNING         1
#define TFM_THRD_STAT_BLOCK           2
#define TFM_THRD_STAT_DETACH          3
#define TFM_THRD_STAT_INVALID         4

/* Security attribute - default as secure */
#define TFM_THRD_ATTR_SECURE_OFFSET   16
#define TFM_THRD_ATTR_SECURE          (0)
#define TFM_THRD_ATTR_NON_SECURE      (1 << TFM_THRD_ATTR_SECURE_OFFSET)

/* Lower value has higher priority */
#define TFM_THRD_PRIOR_MASK           0xFF
#define TFM_THRD_PRIOR_HIGHEST        0x0
#define TFM_THRD_PRIOR_MEDIUM         0x7F
#define TFM_THRD_PRIOR_LOWEST         0xFF

/* Error code */
#define TFM_THRD_SUCCESS              0
#define TFM_THRD_ERR_INVALID_PARAM    1

/* Thread entry function type */
typedef void *(*tfm_thrd_func_t)(void *);

/* Thread type */
struct tfm_thrd_t {
    tfm_thrd_func_t pfn;             /* Entry function        */
    void            *param;          /* Entry parameter       */
    uint8_t         *sp_btm;         /* Stack bottom          */
    uint8_t         *sp_top;         /* Stack top             */
    uint32_t        prior;           /* Priority              */
    uint32_t        status;          /* Status                */

    struct tfm_callee_context_t ctx; /* State context         */
    struct tfm_thrd_t *next;         /* Next thread list node */
};

/*
 * Initialize a thread context with the necessary info.
 *
 * Parameters :
 *  pth         -    pointer of caller provided thread context
 *  pfn         -    thread entry function
 *  param       -    thread entry function parameter
 *  sp_btm      -    stack pointer base (higher address)
 *  sp_top      -    stack pointer top (lower address)
 *
 * Notes :
 *  Thread contex rely on caller allocated memory; initialize members in
 *  context. This function does not insert thread into schedulable list.
 */
void tfm_core_thrd_init(struct tfm_thrd_t *pth,
                        tfm_thrd_func_t pfn, void *param,
                        uint8_t *sp_btm, uint8_t *sp_top);

/* Set thread priority.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *  prior       -     priority value (0~255)
 *
 * Notes :
 *  Set thread priority. Priority is set to THRD_PRIOR_MEDIUM in
 *  tfm_thrd_init().
 */
void __STATIC_INLINE tfm_core_thrd_priority(struct tfm_thrd_t *pth,
                                            uint32_t prior)
{
    pth->prior &= ~TFM_THRD_PRIOR_MASK;
    pth->prior |= prior & TFM_THRD_PRIOR_MASK;
}

/*
 * Set thread security attribute.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *  attr_secure -     THRD_ATTR_SECURE or THRD_ATTR_NON_SECURE
 *
 * Notes
 *  Reuse prior of thread context to shift down non-secure thread priority.
 */
void __STATIC_INLINE tfm_core_thrd_secure(struct tfm_thrd_t *pth,
                                          uint32_t attr_secure)
{
    pth->prior &= ~TFM_THRD_ATTR_NON_SECURE;
    pth->prior |= attr_secure;
}

/*
 * Set thread status.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *  new_status  -     new status of thread
 *
 * Return :
 *  None
 *
 * Notes :
 *  Thread status is not changed if invalid status value inputed.
 */
void tfm_core_thrd_set_status(struct tfm_thrd_t *pth, uint32_t new_status);

/*
 * Get thread status.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *
 * Return :
 *  Status of thread
 */
uint32_t __STATIC_INLINE tfm_core_thrd_get_status(struct tfm_thrd_t *pth)
{
    return pth->status;
}

/*
 * Set thread state return value.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *  retval      -     return value to be set for thread state
 *
 * Notes :
 *  This API is useful for blocked syscall blocking thread. Syscall
 *  could set its return value to the caller before caller goes.
 */
void __STATIC_INLINE tfm_core_thrd_set_retval(struct tfm_thrd_t *pth,
                                              uint32_t retval)
{
    TFM_STATE_RET_VAL(&pth->ctx) = retval;
}

/*
 * Validate thread context and insert it into schedulable list.
 *
 * Parameters :
 *  pth         -     pointer of thread context
 *
 * Return :
 *  THRD_SUCCESS for success. Or an error is returned.
 *
 * Notes :
 *  This function validates thread info. It returns error if thread info
 *  is not correct. Thread is avaliable after successful tfm_thrd_start().
 */
uint32_t tfm_core_thrd_start(struct tfm_thrd_t *pth);

/*
 * Get current running thread.
 *
 * Return :
 *  Current running thread context pointer.
 */
struct tfm_thrd_t *tfm_core_thrd_curr(void);

/*
 * Get next running thread in list.
 *
 * Return :
 *  Pointer of next thread to be run.
 */
struct tfm_thrd_t *tfm_core_thrd_next(void);

/*
 * Start scheduler for scheduling existing threads
 *
 * Parameters:
 *  pth         -     pointer of the caller context collecting thread
 *
 * Notes :
 *  This function should be called only ONCE to start the scheduler.
 *  Caller needs to provide a thread object to collect current context.
 *  The usage of the collected context is caller defined.
 */
void tfm_core_thrd_scheduler_start(struct tfm_thrd_t *pth);

/*
 * Activate a scheduling action after exception.
 *
 * Notes :
 *  This function could be called multiple times before scheduling.
 */
void tfm_core_thrd_reschedule(void);

/*
 * Save current context into 'prev' thread and switch to 'next'.
 *
 * Parameters :
 *  pctx        -     background thread context pointer
 *  curr        -     background thread to be switched out
 *  next        -     thread to be run
 */
void tfm_core_thrd_context_switch(struct tfm_callee_context_t *pctx,
                                  struct tfm_thrd_t *curr,
                                  struct tfm_thrd_t *next);

/*
 * Svcall to exit current running thread.
 *
 * Notes :
 *  Remove current thread out of schedulable list.
 */
void tfm_core_svcall_thrd_exit(void);

/*
 * Exit current running thread for client.
 *
 * Notes:
 *  Must be called in thread mode.
 */
void tfm_core_thrd_exit(void);

#endif
