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

/**
 * The signal number for the blank asserted signal list.
 */
#define NO_SIGNAL          (psa_signal_t)(0x00000000u)

/**
 * The signal number for the Secure Partition message acknowledgment.
 */
#define ASYNC_MSG_REPLY    (psa_signal_t)(0x00000004u)

#endif /* __ASYNC_H__ */
