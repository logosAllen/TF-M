/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 * Copyright (c) 2019 Arm Limited. All rights reserved.
 *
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

#include "flash_layout.h"
#include "region_defs.h"

#include "cy_prot.h"

/*
 * Since CY_PROT_SIZE_XXXs are defined in enum cy_en_prot_size_t, they cannot
 * be used during preprocessing. Specially define the duplicated values here.
 * Expect more smart workaround.
 */
#define PROT_SIZE_2KB_BIT_SHIFT     10U /**< 2 Kilobytes */
#define PROT_SIZE_4KB_BIT_SHIFT     11U /**< 4 Kilobytes */
#define PROT_SIZE_8KB_BIT_SHIFT     12U /**< 8 Kilobytes */
#define PROT_SIZE_16KB_BIT_SHIFT    13U /**< 16 Kilobytes */
#define PROT_SIZE_32KB_BIT_SHIFT    14U /**< 32 Kilobytes */
#define PROT_SIZE_64KB_BIT_SHIFT    15U /**< 64 Kilobytes */
#define PROT_SIZE_128KB_BIT_SHIFT   16U /**< 128 Kilobytes */
#define PROT_SIZE_256KB_BIT_SHIFT   17U /**< 256 Kilobytes */
#define PROT_SIZE_512KB_BIT_SHIFT   18U /**< 512 Kilobytes */

/* This macro depends on the actual CY_PROT_REGIONSIZE_XXX values */
#define REGIONSIZE_TO_BYTES(X)      (1UL << (1 + (X)))

/* The main part size of secure image is fixed as 256KB */
#define SECURE_IMAGE_MAIN_SIZE      REGIONSIZE_TO_BYTES(\
                                        PROT_SIZE_256KB_BIT_SHIFT)

/*
 * The actual SMPU configs with BL2 enabled
 * - BL2 area
 *   - Base address is fixed as the starting address of Flash
 *   - Fixed size as 128KB
 *   - SMPU4
 *     - Base address is the same as that of BL2.
 *     - Region size 128KB. all sub-regions enabled.
 *
 * - Secure primary image.
 *   - Base address is fixed as Flash base address + 128KB
 *   - Size = 256KB main part + additional part (0KB ~ 8KB).
 *     If it requires to increase the non-secure image size, the additional part
 *     can be decreased and move the remaining area to non-secure image.
 *   - SMPU5
 *     - Base address is fixed as Flash base address.
 *     - Region size 512KB. Enable sub-region 2, 3, 4 and 5 to create a 256KB
 *       area for main part.
 *   - SMPU6 (optional). It can be disabled if the entire additional part is
 *     combined into non-secure primary image.
 *     - Base address starts at the end of SMPU5 region
 *     - Region size 0KB ~ 8KB. All sub-regions enabled.
 *
 * - Secure secondary image
 *   - Base address is fixed as Flash base address + 512KB + 64KB
 *   - Size = 256KB main part + additional part (0KB ~ 8KB).
 *     If it requires to increase the non-secure image size, the additional part
 *     can be decreased and move the remaining area to non-secure image.
 *   - SMPU7
 *     - Base address is fixed as Flash base address + 512KB.
 *     - Region size 512KB. Enable sub-region 1, 2, 3 and 4 to create a 256KB
 *       area for main part, starting at offset 576KB
 *   - SMPU8 (optional). It can be disabled if the entire additional part is
 *     combined into non-secure secondary image.
 *     - Base address starts at the end of SMPU7 region
 *     - Region size 0KB ~ 8KB. All sub-regions enabled.
 *
 * - Scracth area, Secure storage, NV counter and unused area
 *   - Base address is fixed as last 24KB of Flash
 *   - Size = 24KB
 *   - SMPU9
 *     - Base address is fixed as last 32KB of Flash.
 *     - Region size 32KB. Disable sub-region 0 and 1.
 *
 * - Privileged secure data area.
 *    - Base address if fixed as SRAM base address.
 *    - Size 128KB.
 *    - SMPU10
 *      - Base address is the same as that of unprivileged data.
 *      - Region size 128KB. All sub-regions enabled.
 *
 *  - Unprivileged secure data area.
 *    - Base address is at the end of SMPU10 region.
 *    - Size 14KB.
 *    - SMPU10
 *      - Base address is the same as that of unprivileged data.
 *      - Region size 16KB. All sub-regions enabled except the last one
 *
 *  - Privileged secure data area for code executable in SRAM
 *    - Base address is at the end of secure data area minus region size.
 *    - Size 2KB.
 *    - SMPU11
 *      - Base address overlaps with the last SMPU10 sub-region.
 *      - Region size 2KB. All sub-regions enabled.
 */

/* SMPU configs can only be changed by privileged secure PC=1 bus masters */
#define COMMON_SMPU_MASTER_CONFIG {\
    .userPermission = CY_PROT_PERM_R, \
    .privPermission = CY_PROT_PERM_RW, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = ONLY_BL2_SPM_MASK, \
}

/* SMPU4 - BL2 image in Flash */
#define SMPU4_BASE       BL2_CODE_START
#define SMPU4_REGIONSIZE PROT_SIZE_128KB_BIT_SHIFT
#define SMPU4_SLAVE_CONFIG {\
    .address = (void *)SMPU4_BASE, \
    .regionSize = SMPU4_REGIONSIZE, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RX, \
    .privPermission = CY_PROT_PERM_RX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU4_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU4_BASE % REGIONSIZE_TO_BYTES(SMPU4_REGIONSIZE)
#error "Flash layout has changed - SMPU4 needs updating"
#endif

/* SMPU4 should cover the whole BL2 image */
#if FLASH_AREA_BL2_SIZE != REGIONSIZE_TO_BYTES(SMPU4_REGIONSIZE)
#error "Flash layout has changed - SMPU4 config needs updating"
#endif

/* The primary partition base address should be fixed at 128KB */
#if FLASH_AREA_IMAGE_0_OFFSET != REGIONSIZE_TO_BYTES(PROT_SIZE_128KB_BIT_SHIFT)
#error "Primary secure image base address offset should be fixed at 128KB"
#endif

/* SMPU5 - secure primary image main part (256KB) in Flash */
#define SMPU5_BASE       FLASH_BASE_ADDRESS
#define SMPU5_REGIONSIZE PROT_SIZE_512KB_BIT_SHIFT
#define SMPU5_SUBREGIONS (CY_PROT_SUBREGION_DIS0 | CY_PROT_SUBREGION_DIS1 | \
                          CY_PROT_SUBREGION_DIS6 | CY_PROT_SUBREGION_DIS7)
#define SMPU5_SLAVE_CONFIG {\
    .address = (void *)SMPU5_BASE, \
    .regionSize = SMPU5_REGIONSIZE, \
    .subregions = SMPU5_SUBREGIONS, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU5_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU5_BASE % REGIONSIZE_TO_BYTES(SMPU5_REGIONSIZE)
#error "Flash layout has changed - SMPU5 needs updating"
#endif

/* SMPU6 - secure primary image (additional part) in Flash */
#define SMPU6_BASE       S_ROM_ALIAS(FLASH_AREA_IMAGE_0_OFFSET + \
                                     SECURE_IMAGE_MAIN_SIZE)
#define SMPU6_REGIONSIZE PROT_SIZE_8KB_BIT_SHIFT
#define SMPU6_SLAVE_CONFIG {\
    .address = (void *)SMPU6_BASE, \
    .regionSize = SMPU6_REGIONSIZE, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU6_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU6_BASE % REGIONSIZE_TO_BYTES(SMPU6_REGIONSIZE)
#error "Flash layout has changed - SMPU6 needs updating"
#endif

/* SMPUs 5 and 6 should cover the whole secure primary image */
#if SECURE_IMAGE_MAX_SIZE != (SECURE_IMAGE_MAIN_SIZE + \
                              REGIONSIZE_TO_BYTES(SMPU6_REGIONSIZE))
#error "Flash layout has changed - SMPU5/SMPU6 config needs updating"
#endif

#if FLASH_AREA_IMAGE_1_OFFSET != \
                        (REGIONSIZE_TO_BYTES(PROT_SIZE_512KB_BIT_SHIFT) + \
                        (REGIONSIZE_TO_BYTES(PROT_SIZE_512KB_BIT_SHIFT) >> 3))
#error "Secondary secure image base address offset should be fixed at 576KB"
#endif

/* SMPU7 - secure secondary image (main part) in Flash */
#define SMPU7_BASE       S_ROM_ALIAS(REGIONSIZE_TO_BYTES(\
                                     PROT_SIZE_512KB_BIT_SHIFT))
#define SMPU7_REGIONSIZE PROT_SIZE_512KB_BIT_SHIFT
#define SMPU7_SUBREGIONS (CY_PROT_SUBREGION_DIS0 | CY_PROT_SUBREGION_DIS5 | \
                          CY_PROT_SUBREGION_DIS6 | CY_PROT_SUBREGION_DIS7)
#define SMPU7_SLAVE_CONFIG {\
    .address = (void *)SMPU7_BASE, \
    .regionSize = SMPU7_REGIONSIZE, \
    .subregions = SMPU7_SUBREGIONS, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU7_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU7_BASE % REGIONSIZE_TO_BYTES(SMPU7_REGIONSIZE)
#error "Flash layout has changed - SMPU7 needs updating"
#endif

/* SMPU8 - secure secondary image (additional part) in Flash */
#define SMPU8_BASE       S_ROM_ALIAS(FLASH_AREA_IMAGE_1_OFFSET + \
                                     SECURE_IMAGE_MAIN_SIZE)
#define SMPU8_REGIONSIZE PROT_SIZE_8KB_BIT_SHIFT
#define SMPU8_SLAVE_CONFIG {\
    .address = (void *)SMPU8_BASE, \
    .regionSize = SMPU8_REGIONSIZE, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_RWX, \
    .privPermission = CY_PROT_PERM_RWX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU8_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU8_BASE % REGIONSIZE_TO_BYTES(SMPU8_REGIONSIZE)
#error "Flash layout has changed - SMPU8 needs updating"
#endif

/* SMPUs 7 and 8 should cover the whole secure secondary image */
#if SECURE_IMAGE_MAX_SIZE != (SECURE_IMAGE_MAIN_SIZE + \
                              REGIONSIZE_TO_BYTES(SMPU8_REGIONSIZE))
#error "Flash layout has changed - SMPU7/SMPU8 config needs updating"
#endif

/*
 * SMPU9 - scratch area, secure storage, NV counters, and unused space in flash
 */
#define SMPU9_BASE       S_ROM_ALIAS(FLASH_TOTAL_SIZE - \
                                REGIONSIZE_TO_BYTES(PROT_SIZE_32KB_BIT_SHIFT))
#define SMPU9_REGIONSIZE PROT_SIZE_32KB_BIT_SHIFT
#define SMPU9_SLAVE_CONFIG {\
    .address = (void *)SMPU9_BASE, \
    .regionSize = SMPU9_REGIONSIZE, \
    .subregions = CY_PROT_SUBREGION_DIS0 | CY_PROT_SUBREGION_DIS1, \
    .userPermission = CY_PROT_PERM_RW, \
    .privPermission = CY_PROT_PERM_RW, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU9_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU9_BASE % REGIONSIZE_TO_BYTES(SMPU9_REGIONSIZE)
#error "Flash layout has changed - SMPU9 needs updating"
#endif

/* SMPU10 - 128KB of privileged secure data at S_DATA_START in SRAM */
#define SMPU10_BASE       S_DATA_START
#define SMPU10_REGIONSIZE PROT_SIZE_128KB_BIT_SHIFT
#define SMPU10_SLAVE_CONFIG {\
    .address = (void *)SMPU10_BASE, \
    .regionSize = SMPU10_REGIONSIZE, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_DISABLED, \
    .privPermission = CY_PROT_PERM_RW, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU10_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU10_BASE % REGIONSIZE_TO_BYTES(SMPU10_REGIONSIZE)
#error "Flash layout has changed - SMPU10 needs updating"
#endif

/* SMPU11 - 16KB of unprivileged secure data in SRAM */
#define SMPU11_BASE       (SMPU10_BASE + REGIONSIZE_TO_BYTES(SMPU10_REGIONSIZE))
#define SMPU11_REGIONSIZE PROT_SIZE_16KB_BIT_SHIFT
#define SMPU11_SLAVE_CONFIG {\
    .address = (void *)SMPU11_BASE, \
    .regionSize = SMPU11_REGIONSIZE, \
    .subregions = CY_PROT_SUBREGION_DIS7, \
    .userPermission = CY_PROT_PERM_RW, \
    .privPermission = CY_PROT_PERM_RW, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU11_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU11_BASE % REGIONSIZE_TO_BYTES(SMPU11_REGIONSIZE)
#error "Flash layout has changed - SMPU11 needs updating"
#endif

/* SMPU12 - 2KB of privileged executable data in SRAM
 * Note: Region overrides last 2Kb of SMPU11 region*/
#define SMPU12_REGIONSIZE PROT_SIZE_2KB_BIT_SHIFT
#define SMPU12_BASE       (SMPU11_BASE + \
                           REGIONSIZE_TO_BYTES(SMPU11_REGIONSIZE) - \
                           REGIONSIZE_TO_BYTES(SMPU12_REGIONSIZE))
#define SMPU12_SLAVE_CONFIG {\
    .address = (void *)SMPU12_BASE, \
    .regionSize = SMPU12_REGIONSIZE, \
    .subregions = ALL_ENABLED, \
    .userPermission = CY_PROT_PERM_DISABLED, \
    .privPermission = CY_PROT_PERM_RX, \
    .secure = true, \
    .pcMatch = false, \
    .pcMask = SECURE_PCS_MASK, \
}
#define SMPU12_MASTER_CONFIG COMMON_SMPU_MASTER_CONFIG

/* SMPU requires base address aligned to size */
#if SMPU12_BASE % REGIONSIZE_TO_BYTES(SMPU12_REGIONSIZE)
#error "Flash layout has changed - SMPU12 needs updating"
#endif

/* S_DATA_UNPRIV_START must be set to the base address of SMPU11 */
#if S_DATA_UNPRIV_START != SMPU11_BASE
#error "S_DATA_UNPRIV_START isn't the base address of SMPU11"
#endif

/* SMPUs 10 and 11 should cover all the secure RAM */
#if S_DATA_SIZE != (REGIONSIZE_TO_BYTES(SMPU10_REGIONSIZE) + \
                    REGIONSIZE_TO_BYTES(SMPU11_REGIONSIZE))
#error "Flash layout has changed - SMPU10/SMPU11 config needs updating"
#endif

#endif /* __SMPU_CONFIG_H__ */
