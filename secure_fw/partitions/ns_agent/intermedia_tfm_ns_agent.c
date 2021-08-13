/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "compiler_ext_defs.h"
#include "config_impl.h"

uint8_t tz_ns_agent_stack[CONFIG_TFM_TZ_NS_AGENT_STACK_SIZE] __aligned(8);
