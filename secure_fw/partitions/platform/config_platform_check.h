/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_PLATFORM_H__
#define __CONFIG_PARTITION_PLATFORM_H__

#include "config_tfm.h"

/* Size of input buffer in platform service */
#ifndef PLATFORM_SERVICE_INPUT_BUFFER_SIZE
#error "PLATFORM_SERVICE_INPUT_BUFFER_SIZE must be explicitly set. Default value: 64."
#endif

/* Size of output buffer in platform service */
#ifndef PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#error "PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE must be explicitly set. Default value: 64."
#endif

/* The stack size of the Platform Secure Partition */
#ifndef PLATFORM_SP_STACK_SIZE
#error "PLATFORM_SP_STACK_SIZE must be explicitly set. Default value: 0x500."
#endif

/* Disable Non-volatile counter module */
#ifndef PLATFORM_NV_COUNTER_MODULE_DISABLED
#error "PLATFORM_NV_COUNTER_MODULE_DISABLED must be explicitly set. Default value: 0."
#endif

#endif /* __CONFIG_PARTITION_PLATFORM_H__ */
