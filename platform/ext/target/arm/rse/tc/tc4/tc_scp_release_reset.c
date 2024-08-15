/*
 * Copyright (c) 2024 Arm Limited. All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "platform_base_address.h"
#include "platform_regs.h"
#include "tc_scp_release_reset.h"
#include "device_definition.h"
#include "host_base_address.h"

#include "atu_rse_drv.h"

int tc_scp_release_reset(void)
{
    enum atu_error_t err;

    err = atu_initialize_region(&ATU_DEV_S,
                                TEMPORARY_ATU_MAPPING_REGION_ID,
                                TEMPORARY_ATU_MAPPING_BASE,
                                SCP_SYSTEM_CONTROL_REGS_PHYS_BASE,
                                SCP_SYSTEM_CONTROL_REGS_SIZE);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    /* SCP SSE-310 System Control Block same as RSE System Control
     * Registers */
    struct rse_sysctrl_t *scp_sysctrl =
        (struct rse_sysctrl_t *)(TEMPORARY_ATU_MAPPING_BASE +
        SCP_SYSTEM_CONTROL_BLOCK_OFFSET);
    scp_sysctrl->cpuwait = 0;

    err = atu_uninitialize_region(&ATU_DEV_S,
                                  TEMPORARY_ATU_MAPPING_REGION_ID);
    if (err != ATU_ERR_NONE) {
        return err;
    }

    return 0;
}
