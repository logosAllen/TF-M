/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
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
 * \file atu_config.c
 * \brief This file defines the atu static configuration structure
 */

#include "atu_config_bl2.h"
#include "atu_rse_drv.h"
#include "host_base_address.h"
#include "platform_base_address.h"
#ifdef RSE_BL2_ENABLE_IMAGE_STAGING
#include "staging_config.h"
#endif

/* Platform dependent config macro is optional */
#if __has_include("atu_plat_dep_static_cfg.h")
#include "atu_plat_dep_static_cfg.h"
#endif
const struct atu_region_map_t atu_regions_static[] =
{
#ifdef RSE_USE_HOST_UART
    /* Non-Secure Uart Slot*/
    {
        .phys_addr = HOST_UART_BASE,
        .log_addr = HOST_UART0_BASE_NS,
        .size = HOST_UART_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
#endif
#ifdef RSE_BL2_ENABLE_IMAGE_STAGING
    {
        .phys_addr = STAGING_AREA_FIP_A_BASE_S_PHYSICAL,
        .log_addr = STAGING_AREA_FIP_A_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
    {
        .phys_addr = HOST_FLASH_FIP_A_BASE_S_PHYSICAL,
        .log_addr = HOST_FLASH_FIP_A_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
#ifndef RSE_GPT_SUPPORT
    {
        .phys_addr = STAGING_AREA_FIP_B_BASE_S_PHYSICAL,
        .log_addr = STAGING_AREA_FIP_B_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
    {
        .phys_addr = HOST_FLASH_FIP_B_BASE_S_PHYSICAL,
        .log_addr = HOST_FLASH_FIP_B_BASE_S,
        .size = HOST_FIP_MAX_SIZE,
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_NON_SECURE_PAS,
    },
#endif /* RSE_GPT_SUPPORT */
#endif /* RSE_BL2_ENABLE_IMAGE_STAGING */
#ifdef TFM_PARTITION_PROTECTED_STORAGE
    {
        .log_addr = HOST_ACCESS_PS_BASE_S,
        .phys_addr = HOST_FLASH0_PS_BASE,
        .size = HOST_FLASH0_PS_SIZE
    },
#endif
#ifdef PLAT_DEP_STATIC_CFG
    PLAT_DEP_STATIC_CFG,
#endif
};

const uint8_t atu_stat_count = ARRAY_SIZE(atu_regions_static);
