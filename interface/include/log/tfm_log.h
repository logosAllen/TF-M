/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_LOG_H__
#define __TFM_LOG_H__

#include "tfm_log_raw.h"

/*
 * Abstracted logging interface.
 * This function is for 'thread mode' calling only!
 */
#define LOG_MSG(...) tfm_log_printf(__VA_ARGS__)

#endif /* __TFM_LOG_H__ */
