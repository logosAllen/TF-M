/*
 * Copyright (c) 2021-2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ASYNC_API_H__
#define __ASYNC_API_H__

#include "psa/client.h"
#include "psa/error.h"

/* The value should not conflict with PSA error status number */
#define TFM_STATUS_POLL_AGAIN                   (-249)

psa_status_t tfm_async_wait_reply(psa_handle_t handle);

#endif /* __ASYNC_API_H__ */
