/*
 * Copyright (c) 2016-2018 Arm Limited
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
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
#include <stdio.h>

#include "cmsis.h"
#include "cmsis_driver_config.h"
#include "Driver_MPC.h"
#include "mpc_config.h"
#include "pc_config.h"
#include "region_defs.h"
#include "RTE_Device.h"

#include "cy_prot.h"

/* driver version */
#define ARM_MPC_DRV_VERSION ARM_DRIVER_VERSION_MAJOR_MINOR(1,0)

/* Driver Version */
static const ARM_DRIVER_VERSION DriverVersion = {
    ARM_MPC_API_VERSION,
    ARM_MPC_DRV_VERSION
};

static ARM_DRIVER_VERSION ARM_MPC_GetVersion(void)
{
    return DriverVersion;
}

/*
 * \brief Translates error codes from native API to CMSIS API.
 *
 * \param[in] err  Error code to translate (\ref mpc_sie200_error_t).
 *
 * \return Returns CMSIS error code.
 */
static int32_t error_trans(cy_en_prot_status_t err)
{
    switch(err) {
    case CY_PROT_SUCCESS:
        return ARM_DRIVER_OK;
    case CY_PROT_BAD_PARAM:
        return ARM_DRIVER_ERROR_PARAMETER;
    case CY_PROT_INVALID_STATE:
        return ARM_MPC_ERR_NOT_INIT;
    case CY_PROT_FAILURE:
    case CY_PROT_UNAVAILABLE:
        return ARM_MPC_ERR_UNSPECIFIED;
    }
}

/* Affect all 8 subregions */
#define ALL_ENABLED 0

/* Map of region sizes. */
static const uintptr_t size_map[] =
    {[CY_PROT_SIZE_4B] = 4,
     [CY_PROT_SIZE_8B] = 8,
     [CY_PROT_SIZE_16B] = 16,
     [CY_PROT_SIZE_32B] = 32,
     [CY_PROT_SIZE_64B] = 64,
     [CY_PROT_SIZE_128B] = 128,
     [CY_PROT_SIZE_256B] = 256,
     [CY_PROT_SIZE_512B] = 512,
     [CY_PROT_SIZE_1KB] = 1024,
     [CY_PROT_SIZE_2KB] = 2 * 1024,
     [CY_PROT_SIZE_4KB] = 4 * 1024,
     [CY_PROT_SIZE_8KB] = 8 * 1024,
     [CY_PROT_SIZE_16KB] = 16 * 1024,
     [CY_PROT_SIZE_32KB] = 32 * 1024,
     [CY_PROT_SIZE_64KB] = 64 * 1024,
     [CY_PROT_SIZE_128KB] = 128 * 1024,
     [CY_PROT_SIZE_256KB] = 256 * 1024,
     [CY_PROT_SIZE_512KB] = 512 * 1024,
     [CY_PROT_SIZE_1MB] = 1024 * 1024,
     [CY_PROT_SIZE_2MB] = 2 * 1024 * 1024,
     [CY_PROT_SIZE_4MB] = 4 * 1024 * 1024,
     [CY_PROT_SIZE_8MB] = 8 * 1024 * 1024,
     [CY_PROT_SIZE_16MB] = 16 * 1024 * 1024,
     [CY_PROT_SIZE_32MB] = 32 * 1024 * 1024,
     [CY_PROT_SIZE_64MB] = 64 * 1024 * 1024,
     [CY_PROT_SIZE_128MB] = 128 * 1024 * 1024,
     [CY_PROT_SIZE_256MB] = 256 * 1024 * 1024,
     [CY_PROT_SIZE_512MB] = 512 * 1024 * 1024,
     [CY_PROT_SIZE_1GB] = 1024 * 1024 * 1024,
     [CY_PROT_SIZE_2GB] = 2U * 1024 * 1024 * 1024,
     [CY_PROT_SIZE_4GB] = 4U * 1024 * 1024 * 1024,
    };

static uintptr_t smpu_limit(const cy_stc_smpu_cfg_t *slave_config)
{
    return (uintptr_t)slave_config->address + size_map[slave_config->regionSize] - 1;
}

typedef struct {
    PROT_SMPU_SMPU_STRUCT_Type *smpu;
    cy_stc_smpu_cfg_t slave_config;
    cy_stc_smpu_cfg_t master_config;
} SMPUx_Resources;

/* Shared Driver wrapper functions */
static int32_t SMPUx_MPC_Initialize(const SMPUx_Resources *smpu_dev)
{
    cy_en_prot_status_t ret;

    printf("%s() - configuring SMPU. smpu_dev->slave_config.subregions = %#x\n", __func__, smpu_dev->slave_config.subregions);
    ret = Cy_Prot_ConfigSmpuSlaveStruct(smpu_dev->smpu, &smpu_dev->slave_config);
    if (ret != CY_PROT_SUCCESS) {
        return error_trans(ret);
    }
    ret = Cy_Prot_ConfigSmpuMasterStruct(smpu_dev->smpu, &smpu_dev->master_config);
    if (ret != CY_PROT_SUCCESS) {
        return error_trans(ret);
    }
    ret = Cy_Prot_EnableSmpuSlaveStruct(smpu_dev->smpu);
    if (ret != CY_PROT_SUCCESS) {
        return error_trans(ret);
    }
    ret = Cy_Prot_EnableSmpuMasterStruct(smpu_dev->smpu);
    return error_trans(ret);
}

static int32_t SMPUx_MPC_Uninitialize(const SMPUx_Resources *smpu_dev)
{
    /* Nothing to be done */
    return ARM_DRIVER_OK;
}

static int32_t SMPUx_MPC_GetBlockSize(const SMPUx_Resources *smpu_dev,
                                      uint32_t* blk_size)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_GetCtrlConfig(const SMPUx_Resources *smpu_dev,
                                       uint32_t* ctrl_val)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_SetCtrlConfig(const SMPUx_Resources *smpu_dev,
                                       uint32_t ctrl)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_GetRegionConfig(const SMPUx_Resources *smpu_dev,
                                         uintptr_t base,
                                         uintptr_t limit,
                                         ARM_MPC_SEC_ATTR* attr)
{
    if (base < (uintptr_t)smpu_dev->slave_config.address) {
        return ARM_MPC_ERR_NOT_IN_RANGE;
    }
    if (limit > smpu_limit(&smpu_dev->slave_config)) {
        return ARM_MPC_ERR_NOT_IN_RANGE;
    }

    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_ConfigRegion(const SMPUx_Resources *smpu_dev,
                                      uintptr_t base,
                                      uintptr_t limit,
                                      ARM_MPC_SEC_ATTR attr)
{
    if (base < (uintptr_t)smpu_dev->slave_config.address) {
        return ARM_MPC_ERR_NOT_IN_RANGE;
    }
    if (limit > smpu_limit(&smpu_dev->slave_config)) {
        return ARM_MPC_ERR_NOT_IN_RANGE;
    }

    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_EnableInterrupt(const SMPUx_Resources *smpu_dev)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static void SMPUx_MPC_DisableInterrupt(const SMPUx_Resources *smpu_dev)
{
}

static void SMPUx_MPC_ClearInterrupt(const SMPUx_Resources *smpu_dev)
{
}

static uint32_t SMPUx_MPC_InterruptState(const SMPUx_Resources *smpu_dev)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

static int32_t SMPUx_MPC_LockDown(const SMPUx_Resources *smpu_dev)
{
    return ARM_DRIVER_ERROR_UNSUPPORTED;
}

/* Per-SMPU macros */
#define DEFINE_SMPU(N) static const SMPUx_Resources SMPU##N##_Resources = { \
    .smpu = PROT_SMPU_SMPU_STRUCT##N, \
    .slave_config = SMPU##N##_SLAVE_CONFIG, \
    .master_config = SMPU##N##_MASTER_CONFIG, \
}; \
\
static int32_t SMPU##N##_MPC_Initialize(void) \
{ \
    return SMPUx_MPC_Initialize(&SMPU##N##_Resources); \
} \
\
static int32_t SMPU##N##_MPC_Uninitialize(void) \
{ \
    return SMPUx_MPC_Uninitialize(&SMPU##N##_Resources); \
} \
\
static int32_t SMPU##N##_MPC_GetBlockSize(uint32_t* blk_size) \
{ \
    return SMPUx_MPC_GetBlockSize(&SMPU##N##_Resources, blk_size); \
} \
\
static int32_t SMPU##N##_MPC_GetCtrlConfig(uint32_t* ctrl_val) \
{ \
    return SMPUx_MPC_GetCtrlConfig(&SMPU##N##_Resources, ctrl_val); \
} \
\
static int32_t SMPU##N##_MPC_SetCtrlConfig(uint32_t ctrl) \
{ \
    return SMPUx_MPC_SetCtrlConfig(&SMPU##N##_Resources, ctrl); \
} \
\
static int32_t SMPU##N##_MPC_GetRegionConfig(uintptr_t base, \
                                         uintptr_t limit, \
                                         ARM_MPC_SEC_ATTR* attr) \
{ \
    return SMPUx_MPC_GetRegionConfig(&SMPU##N##_Resources, base, limit, attr); \
} \
\
static int32_t SMPU##N##_MPC_ConfigRegion(uintptr_t base, \
                                      uintptr_t limit, \
                                      ARM_MPC_SEC_ATTR attr) \
{ \
    return SMPUx_MPC_ConfigRegion(&SMPU##N##_Resources, base, limit, attr); \
} \
\
static int32_t SMPU##N##_MPC_EnableInterrupt(void) \
{ \
    return SMPUx_MPC_EnableInterrupt(&SMPU##N##_Resources); \
} \
\
static void SMPU##N##_MPC_DisableInterrupt(void) \
{ \
    SMPUx_MPC_DisableInterrupt(&SMPU##N##_Resources); \
} \
\
static void SMPU##N##_MPC_ClearInterrupt(void) \
{ \
    SMPUx_MPC_ClearInterrupt(&SMPU##N##_Resources); \
} \
\
static uint32_t SMPU##N##_MPC_InterruptState(void) \
{ \
    return SMPUx_MPC_InterruptState(&SMPU##N##_Resources); \
} \
\
static int32_t SMPU##N##_MPC_LockDown(void) \
{ \
    return SMPUx_MPC_LockDown(&SMPU##N##_Resources); \
} \
\
/* SMPU##N##_MPC Driver CMSIS access structure */ \
extern ARM_DRIVER_MPC Driver_SMPU##N##_MPC; \
ARM_DRIVER_MPC Driver_SMPU##N##_MPC = { \
    .GetVersion       = ARM_MPC_GetVersion, \
    .Initialize       = SMPU##N##_MPC_Initialize, \
    .Uninitialize     = SMPU##N##_MPC_Uninitialize, \
    .GetBlockSize     = SMPU##N##_MPC_GetBlockSize, \
    .GetCtrlConfig    = SMPU##N##_MPC_GetCtrlConfig, \
    .SetCtrlConfig    = SMPU##N##_MPC_SetCtrlConfig, \
    .ConfigRegion     = SMPU##N##_MPC_ConfigRegion, \
    .GetRegionConfig  = SMPU##N##_MPC_GetRegionConfig, \
    .EnableInterrupt  = SMPU##N##_MPC_EnableInterrupt, \
    .DisableInterrupt = SMPU##N##_MPC_DisableInterrupt, \
    .ClearInterrupt   = SMPU##N##_MPC_ClearInterrupt, \
    .InterruptState   = SMPU##N##_MPC_InterruptState, \
    .LockDown         = SMPU##N##_MPC_LockDown, \
};

#if (RTE_SMPU0)
DEFINE_SMPU(0)
#endif /* RTE_SMPU0 */

#if (RTE_SMPU1)
DEFINE_SMPU(1)
#endif /* RTE_SMPU1 */

#if (RTE_SMPU2)
DEFINE_SMPU(2)
#endif /* RTE_SMPU2 */

#if (RTE_SMPU3)
DEFINE_SMPU(3)
#endif /* RTE_SMPU3 */

#if (RTE_SMPU4)
DEFINE_SMPU(4)
#endif /* RTE_SMPU4 */

#if (RTE_SMPU5)
DEFINE_SMPU(5)
#endif /* RTE_SMPU5 */

#if (RTE_SMPU6)
DEFINE_SMPU(6)
#endif /* RTE_SMPU6 */

#if (RTE_SMPU7)
DEFINE_SMPU(7)
#endif /* RTE_SMPU7 */

#if (RTE_SMPU8)
DEFINE_SMPU(8)
#endif /* RTE_SMPU8 */

#if (RTE_SMPU9)
DEFINE_SMPU(9)
#endif /* RTE_SMPU9 */

#if (RTE_SMPU10)
DEFINE_SMPU(10)
#endif /* RTE_SMPU10 */

#if (RTE_SMPU11)
DEFINE_SMPU(11)
#endif /* RTE_SMPU11 */

#if (RTE_SMPU12)
DEFINE_SMPU(12)
#endif /* RTE_SMPU12 */

#if (RTE_SMPU13)
DEFINE_SMPU(13)
#endif /* RTE_SMPU13 */

/* Note that SMPUs 14 and 15 are fixed by romboot */
