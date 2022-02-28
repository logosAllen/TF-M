/*
 * Copyright (c) 2021-2022 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "Driver_ATU.h"
#include "cmsis_driver_config.h"
#include "RTE_Device.h"

typedef struct {
    struct atu_dev_t *dev;  /* ATU device structure */
} ATU_Resources;

#if (RTE_ATU)
/* ATU Driver wrapper functions */
static ATU_Resources ATU_RES = {
    .dev = &ATU_DEV_S,
};

static int32_t ARM_ATU_Initialize(const ATU_Region_Params *params)
{
    enum atu_error_t error;

    uint32_t end_log_addr = params->log_addr + params->size - 1;
    uint8_t ps = get_page_size(ATU_RES.dev);
    uint64_t add_value = (params->phys_addr - params->log_addr) >> ps;

    if (params == NULL) {
        /* Invalid parameters */
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    error = set_start_logical_address(ATU_RES.dev, params->log_addr,
                                      params->region);
    if (error) {
        /* Invalid driver configuration*/
        return ARM_DRIVER_ERROR;
    }

    error = set_end_logical_address(ATU_RES.dev, end_log_addr, params->region);
    if (error) {
        /* Invalid driver configuration*/
        return ARM_DRIVER_ERROR;
    }

    error = set_add_value(ATU_RES.dev, add_value, params->region);
    if (error) {
        /* Invalid driver configuration*/
        return ARM_DRIVER_ERROR;
    }

    error = enable_atu_region(ATU_RES.dev, params->region);
    if (error) {
        /* Invalid driver configuration*/
        return ARM_DRIVER_ERROR;
    }

    return ARM_DRIVER_OK;
}

static int32_t ARM_ATU_Uninitialize(const ATU_Region_Params *params)
{
    enum atu_error_t error;

    if (params == NULL) {
        /* Invalid parameters */
        return ARM_DRIVER_ERROR_PARAMETER;
    }

    error = disable_atu_region(ATU_RES.dev, params->region);
    if (error) {
        /* Invalid driver configuration*/
        return ARM_DRIVER_ERROR;
    }

    return ARM_DRIVER_OK;
}

ARM_DRIVER_ATU Driver_ATU = {
    ARM_ATU_Initialize,
    ARM_ATU_Uninitialize,
};
#endif /* RTE_ATU */
