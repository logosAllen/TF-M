/*
 * Copyright (c) 2023 Arm Limited. All rights reserved.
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

/**
 * \file host_base_address.h
 * \brief This file defines the host memory map addresses accessed by RSS.
 */

#ifndef __HOST_BASE_ADDRESS_H__
#define __HOST_BASE_ADDRESS_H__

#include "platform_base_address.h"
#include "size_defs.h"

#ifndef ALIGN_UP
#define ALIGN_UP(num, align)    (((num) + ((align) - 1)) & ~((align) - 1))
#endif

#ifndef ALIGN_DOWN
#define ALIGN_DOWN(num, align)  ((num) & ~((align) - 1))
#endif

/*
 * Location of AP SRAM.
 */
#define HOST_AP_SHARED_SRAM_PHYS_BASE 0x0
#define HOST_AP_SHARED_SRAM_PHYS_SIZE 0x100000
#define HOST_AP_SHARED_SRAM_PHYS_LIMIT \
    (HOST_AP_SHARED_SRAM_PHYS_BASE + HOST_AP_SHARED_SRAM_PHYS_SIZE-1)

/* Host Addresses for ATU setup */
#define RSS_ATU_BASE_ID 0

enum rss_atu_ids {
    /*
     * ATU regions for loading firmware in BL2. Reused per firmware. Not used
     * outside BL2.
     */

    /* ID to use for region loading the header of an image */
    RSS_ATU_IMG_HDR_LOAD_ID = RSS_ATU_BASE_ID,
    /* ID to use for region loading the rest of an image */
    RSS_ATU_IMG_CODE_LOAD_ID,
    /* ID to use for region initialising firmware */
    RSS_ATU_FW_INIT_ID,

    /*
     * ATU regions left open after BL2 to allow continued access so cannot be
     * reused.
     */

    /* ATU region ID for programming NI-Tower */
    RSS_ATU_NI_TOWER_ID,
    /* ATU region ID for GPC SMMU */
    RSS_ATU_GPC_SMMU_ID,
};

/* The ATU has a minimum size and all regions are restricted to align with it */
#define RSS_ATU_PAGE_SIZE           0x2000U /* 8KB */

/*
 * In flash the image is layed out like so:
 *
 * ┌────────┬──────┬─────────┐
 * │ HEADER │ CODE │ TRAILER │
 * ├────────┴──────┴─────────┤
 * │ Flash Image             │
 * └─────────────────────────┘
 *
 * However, when the image is loaded the CODE region needs to be at the start
 * of the memory for the host firmware to load.
 *
 * ┌──────┐
 * │ CODE │
 * ├──────┴─────────┐
 * │ ITCM           │
 * └────────────────┘
 *
 * MCU Boot requires a contiguous copy. To allow this while moving the header
 * to a different memory region the ATU can be used to remap contigous logical
 * addresses to different locations.
 *
 * The ATU has a fixed size page which limits where boundaries can be. In order
 * to Gave the boundary match the header code boundary of the image, the image
 * is aligned in logical memory so the boundaries match.
 *
 *                  ┌───────────┐         ┌─────────────────────────┐
 * Physical Memory  │ Somewhere │         │ ITCM                    │
 *                  └──┬────────┤         ├──────┬─────────┬────────┘
 *                     │ HEADER │         │ CODE │ TRAILER │
 *                     └───▲────┘         └──────┴─▲───────┘
 *                         │                       │
 *                         │                       │
 *                  ┌──────┴─────┬─────────────────┴───────┐
 *  Logical Memory  │ ATU HEADER │ ATU CODE                │
 *                  └───┬────────┼──────┬─────────┬────────┘
 *                      │ HEADER │ CODE │ TRAILER │
 *                      └────────┴──────┴─────────┘
 *
 * If there is space at the end of the ITCM then the header can be placed there
 * effectively wrapping the beging of the copy to end.
 *
 *                 ┌─────────────────────────┐
 * Physical Memory │ ITCM                    │
 *                 ├──────┬─────────┬────────┤
 *                 │ CODE │ TRAILER │ HEADER │
 *                 ├──────┴─────────┴────────┤
 *                 │ ATU CODE                │
 *                 └──────────▲─┬────────────┤
 *                            │ │ ATU HEADER │
 *                            │ └──────▲─────┘
 *                        ┌───┼────────┘
 *                        │   └────────────┐
 *                 ┌──────┴─────┬──────────┴──────────────┐
 * Logical Memory  │ ATU HEADER │ ATU CODE                │
 *                 └───┬────────┼──────┬─────────┬────────┘
 *                     │ HEADER │ CODE │ TRAILER │
 *                     └────────┴──────┴─────────┘
 *
 * Alternatively the header and/or trailer could be mapped to a different
 * memory such as the DTCM allowing the total image to be larger than the
 * original memory as long as the code fits. Remapping the trailer as well will
 * require an additional ATU region.
 *
 * Note: Regions not to scale
 */


#define RSS_IMG_HDR_ATU_SIZE    ALIGN_UP(BL2_HEADER_SIZE, RSS_ATU_PAGE_SIZE)

/*
 * RSS ATU Regions for image loading
 * Note: these need to consistent with values used when signing the images.
 * Note: MCU Boot requires that the logical addresses do not overlap.
 */

/* MCP ATU HEADER logical address start */
#define HOST_MCP_HDR_ATU_BASE_S     HOST_ACCESS_BASE_S
/* MCP Code region and MCP ATU CODE logical address start */
#define HOST_MCP_CODE_BASE_S        \
    (HOST_MCP_HDR_ATU_BASE_S + RSS_IMG_HDR_ATU_SIZE)
/* MCP Image address start, offset so end of HEADER is at end of ATU HEADER */
#define HOST_MCP_IMG_BASE_S         (HOST_MCP_CODE_BASE_S - BL2_HEADER_SIZE)
/* MCP ITCM physical address start */
#define HOST_MCP_PHYS_BASE          0x2000000000000ULL
/* MCP ATU CODE size (aligned size of MCP image) */
#define HOST_MCP_ATU_SIZE           \
    ALIGN_UP(SIZE_DEF_MCP_IMAGE, RSS_ATU_PAGE_SIZE)
/* MCP HEADER physical address start (mapped to end of MCP ITCM) */
#define HOST_MCP_HDR_PHYS_BASE      \
     (HOST_MCP_PHYS_BASE + HOST_MCP_ATU_SIZE - RSS_IMG_HDR_ATU_SIZE)
/* ATU ID for MCP ATU HEADER region */
#define HOST_MCP_IMG_HDR_ATU_ID     RSS_ATU_IMG_HDR_LOAD_ID
/* ATU ID for MCP ATU CODE region */
#define HOST_MCP_IMG_CODE_ATU_ID    RSS_ATU_IMG_CODE_LOAD_ID

/* SCP ATU HEADER logical address start */
#define HOST_SCP_HDR_ATU_BASE_S     (HOST_MCP_CODE_BASE_S + HOST_MCP_ATU_SIZE)
/* SCP Code region and SCP ATU CODE logical address start */
#define HOST_SCP_CODE_BASE_S        \
    (HOST_SCP_HDR_ATU_BASE_S + RSS_IMG_HDR_ATU_SIZE)
/* SCP Image address start, offset so end of HEADER is at end of ATU HEADER */
#define HOST_SCP_IMG_BASE_S         (HOST_SCP_CODE_BASE_S - BL2_HEADER_SIZE)
/* SCP ITCM physical address start */
#define HOST_SCP_PHYS_BASE          0x1000000000000ULL
/* SCP ATU CODE size (aligned size of SCP image) */
#define HOST_SCP_ATU_SIZE           \
    ALIGN_UP(SIZE_DEF_SCP_IMAGE, RSS_ATU_PAGE_SIZE)
/* SCP HEADER physical address start (mapped to end of SCP ITCM) */
#define HOST_SCP_HDR_PHYS_BASE      \
     (HOST_SCP_PHYS_BASE + HOST_SCP_ATU_SIZE - RSS_IMG_HDR_ATU_SIZE)
/* ATU ID for SCP ATU HEADER region */
#define HOST_SCP_IMG_HDR_ATU_ID     RSS_ATU_IMG_HDR_LOAD_ID
/* ATU ID for SCP ATU CODE region */
#define HOST_SCP_IMG_CODE_ATU_ID    RSS_ATU_IMG_CODE_LOAD_ID

/*
 * All LCP use the same ATU region but map it to a different physical address
 * The physical address is the cluster utility space in SCP which has an
 * address translation window for each LCP.
 */

/* LCP ATU HEADER logical address start */
#define HOST_LCP_HDR_ATU_BASE_S     (HOST_SCP_CODE_BASE_S + HOST_SCP_ATU_SIZE)
/* LCP Code region and LCP ATU CODE logical address start */
#define HOST_LCP_CODE_BASE_S        \
    (HOST_LCP_HDR_ATU_BASE_S + RSS_IMG_HDR_ATU_SIZE)
/* LCP Image address start, offset so end of HEADER is at end of ATU HEADER */
#define HOST_LCP_IMG_BASE_S         (HOST_LCP_CODE_BASE_S - BL2_HEADER_SIZE)
/* LCP0 ITCM window in AP address start */
#define HOST_LCP_0_PHYS_BASE        0x0000200050000ULL
/* Offset between LCP ITCM windows */
#define HOST_LCP_N_PHYS_OFFSET      0x200000U /*2 MB*/
/* LCP ITCM window in AP address start for LCP N*/
#define HOST_LCP_N_PHYS_BASE(n)     \
    (HOST_LCP_0_PHYS_BASE + HOST_LCP_N_PHYS_OFFSET * n)
/* LCP ATU CODE size (aligned size of LCP image) */
#define HOST_LCP_ATU_SIZE           \
    ALIGN_UP(SIZE_DEF_LCP_IMAGE, RSS_ATU_PAGE_SIZE)
/* LCP HEADER physical address start (mapped to end of LCP0 ITCM) */
#define HOST_LCP_0_PHYS_HDR_BASE \
    (HOST_LCP_0_PHYS_BASE + HOST_LCP_ATU_SIZE - RSS_IMG_HDR_ATU_SIZE)
/* ATU ID for LCP ATU HEADER region */
#define HOST_LCP_IMG_HDR_ATU_ID     RSS_ATU_IMG_HDR_LOAD_ID
/* ATU ID for LCP ATU CODE region */
#define HOST_LCP_IMG_CODE_ATU_ID    RSS_ATU_IMG_CODE_LOAD_ID

/* AP BL1 ATU HEADER logical address start */
#define HOST_AP_BL1_HDR_ATU_BASE_S     (HOST_LCP_CODE_BASE_S + HOST_LCP_ATU_SIZE)
/*  AP BL1 Code region and SCP ATU CODE logical address start */
#define HOST_AP_BL1_CODE_BASE_S        (HOST_AP_BL1_HDR_ATU_BASE_S + RSS_IMG_HDR_ATU_SIZE)
/*  AP BL1 Image address start, offset so end of HEADER is at end of ATU HEADER */
#define HOST_AP_BL1_IMG_BASE_S         (HOST_AP_BL1_CODE_BASE_S - BL2_HEADER_SIZE)
/*  AP BL1 ITCM physical address start */
#define HOST_AP_BL1_PHYS_BASE          0x0000000000000ULL
/*  AP BL1 ATU CODE size (aligned size of SCP image) */
#define HOST_AP_BL1_ATU_SIZE           ALIGN_UP(SIZE_DEF_AP_BL1_IMAGE, RSS_ATU_PAGE_SIZE)
/* AP BL1 HEADER physical address start (mapped to end of AP ITCM) */
#define HOST_AP_BL1_HDR_PHYS_BASE \
     (HOST_AP_BL1_PHYS_BASE + HOST_AP_BL1_ATU_SIZE - RSS_IMG_HDR_ATU_SIZE)
/*  AP BL1 ID for SCP ATU HEADER region */
#define HOST_AP_BL1_IMG_HDR_ATU_ID     RSS_ATU_IMG_HDR_LOAD_ID
/*  AP BL1 ID for SCP ATU CODE region */
#define HOST_AP_BL1_IMG_CODE_ATU_ID    RSS_ATU_IMG_CODE_LOAD_ID

/* Last rss logical address used for loading images */
#define RSS_IMAGE_LOADING_END   (HOST_AP_BL1_CODE_BASE_S + HOST_AP_BL1_ATU_SIZE)

/*
 * RSS ATU Regions for accessing the mscp sysctrl registers.
 * These will not be used at the same time so logical addresses can overlap.
 */

/* MCP sysctrl region logical address start */
#define HOST_MCP_INIT_CTRL_BASE_S    RSS_IMAGE_LOADING_END
/* MCP sysctrl region physical address start */
#define HOST_MCP_INIT_CTRL_PHYS_BASE 0x2000050020000ULL
/* MCP sysctrl region ATU size */
#define HOST_MCP_INIT_CTRL_SIZE      ALIGN_UP(0x1000U, RSS_ATU_PAGE_SIZE)
/* MCP sysctrl region ATU id */
#define HOST_MCP_INIT_CTRL_ATU_ID    RSS_ATU_FW_INIT_ID

/* SCP sysctrl region logical address start */
#define HOST_SCP_INIT_CTRL_BASE_S    RSS_IMAGE_LOADING_END
/* SCP sysctrl region physical address start */
#define HOST_SCP_INIT_CTRL_PHYS_BASE 0x1000050050000ULL
/* SCP sysctrl region ATU size */
#define HOST_SCP_INIT_CTRL_SIZE      ALIGN_UP(0x1000U, RSS_ATU_PAGE_SIZE)
/* SCP sysctrl region ATU id */
#define HOST_SCP_INIT_CTRL_ATU_ID    RSS_ATU_FW_INIT_ID

/* ATU region mapping to access System Control NI-Tower */
#define HOST_SYSCTRL_NI_TOWER_BASE     \
    (HOST_SCP_INIT_CTRL_BASE_S + HOST_SCP_INIT_CTRL_SIZE)
#define HOST_SYSCTRL_NI_TOWER_PHYS_BASE 0x000020000000ULL
#define HOST_SYSCTRL_NI_TOWER_SIZE      ALIGN_UP(0x1000000U, RSS_ATU_PAGE_SIZE)
#define HOST_SYSCTRL_NI_TOWER_ATU_ID    RSS_ATU_NI_TOWER_ID

/* ATU region mapping to access GPC SMMU */
#define HOST_GPC_SMMU_BASE         \
    (HOST_SYSCTRL_NI_TOWER_BASE + HOST_SYSCTRL_NI_TOWER_SIZE)
#define HOST_GPC_SMMU_PHYS_BASE    0x300000000ULL
#define HOST_GPC_SMMU_SIZE         0x100000
#define HOST_GPC_SMMU_ATU_ID       RSS_ATU_NI_TOWER_ID

/* ATU region mapping to access System Control NI-Tower */
#define HOST_PERIPH_NI_TOWER_BASE         HOST_ACCESS_BASE_NS
#define HOST_PERIPH_NI_TOWER_PHYS_BASE    0x000022000000ULL
#define HOST_PERIPH_NI_TOWER_SIZE         0x1000000
#define HOST_PERIPH_NI_TOWER_ATU_ID       RSS_ATU_NI_TOWER_ID

#endif  /* __HOST_BASE_ADDRESS_H__ */
