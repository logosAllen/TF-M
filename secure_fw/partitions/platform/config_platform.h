/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_PLATFORM_H__
#define __CONFIG_PARTITION_PLATFORM_H__


/* Size of input buffer in platform service. */
#ifndef PLATFORM_SERVICE_INPUT_BUFFER_SIZE
#define PLATFORM_SERVICE_INPUT_BUFFER_SIZE     64
#endif

/* Size of output buffer in platform service. */
#ifndef PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE
#define PLATFORM_SERVICE_OUTPUT_BUFFER_SIZE    64
#endif

/* The stack size of the Platform Secure Partition. */
#ifndef PLATFORM_SP_STACK_SIZE
#define PLATFORM_SP_STACK_SIZE                 0x500
#endif

/* Disable Non-volatile counter module. */
#ifndef PLATFORM_NV_COUNTER_MODULE_DISABLED
/* Enabled by default. Please change to 1 if needs to be disabled. */
#define PLATFORM_NV_COUNTER_MODULE_DISABLED    0
#endif


#endif /* __CONFIG_PARTITION_PLATFORM_H__ */
