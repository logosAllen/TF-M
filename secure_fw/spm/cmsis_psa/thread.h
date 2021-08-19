/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __M_THREAD_H__ /* Extra M as thread.h is common. */
#define __M_THREAD_H__

#include <stdint.h>
#include <stddef.h>

/* This file defines necessary thread interfaces to be implemented. */

/* State code */
#define THRD_STATE_CREATING       0
#define THRD_STATE_RUNNABLE       1
#define THRD_STATE_BLOCK          2
#define THRD_STATE_DETACH         3
#define THRD_STATE_INVALID        4

/* Lower value has higher priority */
#define THRD_PRIOR_HIGHEST        0x0
#define THRD_PRIOR_HIGH           0xF
#define THRD_PRIOR_MEDIUM         0x1F
#define THRD_PRIOR_LOW            0x7F
#define THRD_PRIOR_LOWEST         0xFF

/* Error code */
#define THRD_SUCCESS              0
#define THRD_ERR_GENERIC          1

/* Thread entry function type */
typedef void *(*thrd_fn_t)(void *);

/* Thread context */
struct thread_t {
    uint8_t         priority;           /* priority                     */
    uint8_t         state;              /* state                        */
    uint16_t        flags;              /* specific flags               */
    void            *p_thrd_data;       /* thread data                  */
    struct thread_t *next;              /* next thread in list          */
};

/*
 * Initialize a thread context with the necessary info.
 *
 * Parameters :
 *  p_thrd         -    pointer of caller provided thread context
 *  xmodule        -    module to be bind with current thread
 *  xpriority      -    initial priority
 *
 * Note :
 *  Thread contex rely on caller allocated memory; initialize members in
 *  context. This function does not insert thread into schedulable list.
 */
#define THRD_INIT(p_thrd, p_data, xpriority) do {                       \
                        (p_thrd)->priority      = (uint8_t)(xpriority); \
                        (p_thrd)->state         = THRD_STATE_CREATING;  \
                        (p_thrd)->flags         = 0;                    \
                        (p_thrd)->p_thrd_data   = p_data;               \
                    } while (0)

/*
 * Set thread priority.
 *
 * Parameters :
 *  p_thrd         -     pointer of thread context
 *  xpriority       -    priority value (0~255)
 *
 * Note :
 *  Set thread priority. The new priority may not take place
 *  at once.
 */
#define THRD_SET_PRIORITY(p_thrd, xpriority) do {                  \
                        p_thrd->priority = (uint8_t)(priority);    \
                    } while (0)

/*
 * Set thread state.
 *
 * Parameters :
 *  p_thrd         -     pointer of thread context
 *  new_state      -     new state of thread
 *
 * Return :
 *  None
 *
 * Note :
 *  Thread state is not changed if invalid state value inputted.
 */
void thrd_set_state(struct thread_t *p_thrd, uint32_t new_state);

/*
 * Validate thread context and insert it into schedulable list.
 *
 * Parameters :
 *  p_thrd         -     pointer of thread context
 *  fn             -     thread entry
 *  param          -     thread entry param
 *  sp_limit       -     stack limit addr
 *  sp             -     current stack pointer
 *
 * Note :
 *  This function commit thread context under management of the scheduler.
 */
void thrd_start(struct thread_t *p_thrd,
                thrd_fn_t fn, void *param,
                uintptr_t sp_limit, uintptr_t sp);

/*
 * Get next thread to run in list.
 *
 * Return :
 *  Pointer of next thread to run.
 */
struct thread_t *thrd_next(void);

/*
 * Start scheduling all linked threads.
 *
 * ppth            -     placeholder for the first thread.
 *
 * Return :
 *  A specific pattern for caller usage.
 */
uint32_t thrd_start_scheduler(struct thread_t **ppth);


/* Sync object */

/* A magic for corruption detecting */
#ifndef NDEBUG
#define THRD_SYNC_MAGIC                0x776f626a
#endif

struct sync_obj_t {
#ifndef NDEBUG
    uint32_t magic;                    /* 'wobj'               */
#endif
    struct thread_t *owner;            /* sync blocked thread */
};

#define THRD_SYNC_INIT(p_syncobj) do {                            \
                            (p_syncobj)->magic = THRD_SYNC_MAGIC; \
                            (p_syncobj)->owner = NULL;            \
                        } while (0)

/*
 * Wait on an sync object.
 *
 * Parameters:
 *  p_syncobj      -    The pointer of sync object allocated by the caller
 *  pth        -    Which thread is going to wait on p_syncobj.
 *
 * Notes:
 *  Block caller thread by calling this function.
 */
void thrd_wait_on(struct sync_obj_t *p_syncobj, struct thread_t *pth);

/*
 * Wake up an sync object.
 *
 * Parameters :
 *  p_syncobj      -    The pointer of sync object allocated by the caller
 *  retcode    -    Value to be returned to owner
 *
 * Notes:
 *  Wake up the blocked thread and set 'retcode' as the return value.
 */
void thrd_wake_up(struct sync_obj_t *p_syncobj, uint32_t retcode);

#endif /* __M_THREAD_H__ */
