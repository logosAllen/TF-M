/*
 * Copyright (c) 2023 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing software
 * distributed under the License is distributed on an "AS IS" BASIS
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * \file host_device_definition.h
 * \brief The structure definitions in this file are exported based on the
 * peripheral definitions from device_cfg.h.
 */

#ifndef __HOST_DEVICE_DEFINITION_H__
#define __HOST_DEVICE_DEFINITION_H__

#include "host_device_cfg.h"
#include "host_base_address.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Message Handling Units (MHU) */
#ifdef MHU_V3_AP_MONITOR_TO_RSS
#include "mhu_v3_x.h"
extern struct mhu_v3_x_wrapper_dev_t MHU_AP_MONITOR_TO_RSS_DEV;
#endif

#ifdef MHU_V3_RSS_TO_AP_MONITOR
#include "mhu_v3_x.h"
extern struct mhu_v3_x_wrapper_dev_t MHU_RSS_TO_AP_MONITOR_DEV;

/* MHUv3 Wrapper Macros */
/* Flag Value used for AP<->RSS specific doorbell communication */
#define MHU3_PBX_DBCH_FLAG_AP_COMMS     UINT32_C(0x2)

/* Size of shared outband message buffer in bytes */
#define MHU3_OUTBAND_BUF_SIZE           UINT64_C(0x1000)
#define MHU3_OUTBAND_BUF_HEADER_SIZE    UINT64_C(0x4)

/* Base of shared outband mesage buffer */
#define MHU3_OUTBAND_BUF_BASE           HOST_AP_RSS_MAILBOX_BASE_S
#endif

#ifdef MHU_V3_SCP_TO_RSS
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_V3_SCP_TO_RSS_DEV;
extern struct mhu_v3_x_wrapper_dev_t MHU_SCP_TO_RSS_DEV;
#endif

#ifdef MHU_V3_RSS_TO_SCP
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_V3_RSS_TO_SCP_DEV;
extern struct mhu_v3_x_wrapper_dev_t MHU_RSS_TO_SCP_DEV;
#endif

#ifdef __cplusplus
}
#endif

#endif  /* __HOST_DEVICE_DEFINITION_H__ */
