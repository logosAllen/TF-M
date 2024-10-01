/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SCMI_AGENT_PLAT_DEFS_H__
#define __SCMI_AGENT_PLAT_DEFS_H__

#include "platform_base_address.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Base address and size of shared memory with SCP for SCMI transport */
#define SCP_SHARED_MEMORY_BASE HOST_SCP_COMMS_BASE_S
#define SCP_SHARED_MEMORY_SIZE 128U

#ifdef __cplusplus
}
#endif

#endif /* __SCMI_AGENT_PLAT_DEFS_H__ */
