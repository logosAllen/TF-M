/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 * SPDX-License-Identifier: Apache-2.0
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

#ifndef __SMPU_CONFIG_H__
#define __SMPU_CONFIG_H__

/* The actual SMPU configs */

/* SMPU configs can only be changed by privileged secure PC=1 bus masters */
#define COMMON_SMPU_MASTER_CONFIG {\
    .userPermission = CY_PROT_PERM_R, \
    .privPermission = CY_PROT_PERM_RW, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = ONLY_BL2_SPM_MASK, \
}

/* Flash - BL2 image */
#define SMPU5_SLAVE_CONFIG {\
    .address = (void *)BL2_CODE_START, \
    .regionSize = CY_PROT_SIZE_128KB, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU5_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* Flash - secure primary image */
#define SMPU6_SLAVE_CONFIG {\
    .address = (void *)S_CODE_START, \
    .regionSize = CY_PROT_SIZE_256KB, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU6_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* Most of secondary images  - 0x10088000..0x100c0000 */
#define SMPU7_SLAVE_CONFIG {\
    .address = (void *)(CY_FLASH_BASE + 512*1024), \
    .regionSize = CY_PROT_SIZE_256KB, \
    .subregions = CY_PROT_SUBREGION_DIS0, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU7_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* Flash - rest of secondary images, scratch space, secure storage, NV counters, and unused space */
#define SMPU8_SLAVE_CONFIG {\
    .address = (void *)(CY_FLASH_BASE + 3*256*1024), \
    .regionSize = CY_PROT_SIZE_256KB, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU8_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SRAM - 128KB at S_DATA_START */
#define SMPU9_SLAVE_CONFIG {\
    .address = (void *)S_DATA_START, \
    .regionSize = CY_PROT_SIZE_128KB, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_DISABLED, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU9_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SRAM - remaining 16KB */
#define SMPU10_SLAVE_CONFIG {\
    .address = (void *)(S_DATA_START + 128*1024), \
    .regionSize = CY_PROT_SIZE_16KB, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_DISABLED, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU10_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

#endif /* __SMPU_CONFIG_H__ */
