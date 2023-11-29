/*
 * Copyright (c) 2023 Cypress Semiconductor Corporation (an Infineon company)
 * or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ASYNC_H__
#define __ASYNC_H__

#include "psa/error.h"

/* Value for no signal is set. */
#define NO_SIGNAL          ((psa_signal_t)0x0)

/* Value for the Secure Partition message acknowledgment. */
#define ASYNC_MSG_REPLY    ((psa_signal_t)0x4)

#endif /* __ASYNC_H__ */
