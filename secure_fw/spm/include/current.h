/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CURRENT_H__
#define __CURRENT_H__

#include "thread.h"
#include "utilities.h"

/* Pointer of current thread */
extern struct thread_t *p_curr_thrd;

/* A preprocessor to indicate this is not a local variable */
#define CURRENT_THREAD p_curr_thrd

/* Get partition by thread or context data */
#define GET_THRD_OWNER(x)        TO_CONTAINER(x, struct partition_t, thrd)
#define GET_CTX_OWNER(x)         TO_CONTAINER(x, struct partition_t, ctx_ctrl)

/* Set thread context control data */
#define SET_THRD_CTX_CTRL(x)     CURRENT_THREAD->p_context_ctrl = (void *)(x)

/* Get current component */
#define GET_CURRENT_COMPONENT    GET_CTX_OWNER(CURRENT_THREAD->p_context_ctrl)

/* Set current component */
#define SET_CURRENT_COMPONENT(p) SET_THRD_CTX_CTRL((p)->p_context_ctrl)

#endif /* __CURRENT_H__ */
