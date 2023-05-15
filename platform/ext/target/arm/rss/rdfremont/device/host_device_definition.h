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

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Each chip has 64 GiB AP address range for peripheral as follows:
 * Chip 0: 0 - 64 GiB
 * Chip 1: 64 - 128 GiB
 * Chip 2: 128 - 192 GiB
 * Chip 3: 192 - 256 GiB
 */
#define HOST_REMOTE_CHIP_PERIPH_OFFSET(chip_id) \
    (64ULL * 1024 * 1024 * 1024 * chip_id)


/* Message Handling Units (MHU) */
#ifdef MHU_V3_AP_MONITOR_TO_RSS
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_AP_MONITOR_TO_RSS_DEV;
#endif

#ifdef MHU_V3_RSS_TO_AP_MONITOR
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_RSS_TO_AP_MONITOR_DEV;
#endif

/* GPC SMMU related definitions */
#define PLAT_ARM_SMMUV3_ROOT_REG_OFFSET (0xA0000)
#define SMMU_ROOT_PAGE_OFFSET           (PLAT_ARM_SMMUV3_ROOT_REG_OFFSET)
#define SMMU_ROOT_CR0                   (SMMU_ROOT_PAGE_OFFSET + 0x0020)

/* SMMU_ROOT_CR0 register fields */
#define SMMU_ROOT_CR0_GPCEN             (1UL << 1)
#define SMMU_ROOT_CR0_ACCESSEN          (1UL << 0)

#ifdef MHU_V3_SCP_TO_RSS
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_V3_SCP_TO_RSS_DEV;
#endif

#ifdef MHU_V3_RSS_TO_SCP
#include "mhu_v3_x.h"
extern struct mhu_v3_x_dev_t MHU_V3_RSS_TO_SCP_DEV;
#endif

#ifdef SYSCTRL_NI_TOWER
#include "ni_tower_drv.h"
extern struct ni_tower_dev SYSCTRL_NI_TOWER_DEV;
#endif

#ifdef PERIPH_NI_TOWER
#include "ni_tower_drv.h"
extern struct ni_tower_dev PERIPH_NI_TOWER_DEV;
#endif

#ifdef HOST_SCP
#include "mscp_drv.h"
extern struct mscp_dev_t HOST_SCP_DEV;
#endif

#ifdef HOST_MCP
#include "mscp_drv.h"
extern struct mscp_dev_t HOST_MCP_DEV;
#endif

#ifdef __cplusplus
}
#endif

#endif  /* __HOST_DEVICE_DEFINITION_H__ */
