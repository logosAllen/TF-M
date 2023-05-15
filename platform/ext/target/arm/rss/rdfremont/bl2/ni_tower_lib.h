/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __NI_TOWER_LIB_H__
#define __NI_TOWER_LIB_H__

#include "ni_tower_rss_drv.h"

#include <stdint.h>

#define ARRAY_SIZE(arr) (sizeof(arr)/sizeof(arr[0]))

/* Platform specific apu region initialization macro wrapper */
#define INIT_APU_REGION(base, end, perm)        \
    {                                           \
        .base_addr = base,                      \
        .end_addr = end,                        \
        .background = NI_T_FOREGROUND,          \
        .permissions = { perm, 0, 0, 0 },       \
        .entity_ids = { 0, 0, 0, 0 },           \
        .id_valid = NI_T_ID_VALID_NONE,         \
        .region_enable = NI_T_REGION_ENABLE,    \
        .lock = NI_T_UNLOCK                     \
    }

/* Interface ID of xSNI components */
enum sysctrl_xSNI_ids {
    SYSCTRL_APP_ASNI_ID = 0x0,
    SYSCTRL_LCP_ASNI_ID,
    SYSCTRL_MCP_ASNI_ID,
    SYSCTRL_RSS_MAIN_ASNI_ID,
    SYSCTRL_RSS_SCP_ASNI_ID,
    SYSCTRL_SCP_ASNI_ID
};

/* Interface ID of xMNI components */
enum sysctrl_xMNI_ids {
    SYSCTRL_APP_AMNI_ID = 0x0,
    SYSCTRL_APP_MCP_AMNI_ID,
    SYSCTRL_APP_SCP_AMNI_ID,
    SYSCTRL_LCP_AMNI_ID,
    SYSCTRL_LCP_SCP_AMNI_ID,
    SYSCTRL_RSM_AMNI_ID,
    SYSCTRL_RSS_MCP_AMNI_ID,
    SYSCTRL_RSS_SCP_AMNI_ID,
    SYSCTRL_CMN_PMNI_ID,
    SYSCTRL_RSM_PMNI_ID,
    SYSCTRL_TCU_PMNI_ID,

    SYSCTRL_CONFIG_SPACE_ID = 0xF
};

/* APU IDs of the initiator for filter access */
enum sysctrl_apu_filter_ids {
    SYSCTRL_MCP_APU_ID = 0x3C,
    SYSCTRL_SCP_APU_ID = 0x3D,
    SYSCTRL_RSS_APU_ID = 0x3E,
    SYSCTRL_DAP_APU_ID = 0x3F,
};

/* Interface ID of Peripheral xMNI components */
enum periph_xMNI_ids {
    PERIPH_RAM_AMNI_ID = 0x0,
    PERIPH_ECCREG_PMNI_ID,
    PERIPH_GTIMERCTRL_PMNI_ID,
    PERIPH_NSGENWDOG_PMNI_ID,
    PERIPH_NSGTIMER_PMNI_ID,
    PERIPH_NSUART0_PMNI_ID,
    PERIPH_NSUART1_PMNI_ID,
    PERIPH_ROOTGENWDOG_PMNI_ID,
    PERIPH_SECGENWDOG_PMNI_ID,
    PERIPH_SECGTIMER_PMNI_ID,
    PERIPH_SECUART_PMNI_ID
};

/**
 * \brief Programs NI-Tower PSAM and APU
 *
 * \param[in] chip_addr_offset  Offset address based on current Chip ID
 *
 * \return Returns 1 if there is an error, else 0.
 */
int32_t program_sysctrl_ni_tower(uint64_t chip_addr_offset);

/**
 * \brief Program NI-Tower peripheral block APU
 *
 * \return Returns 1 if there is an error, else 0.
 */
int32_t program_periph_ni_tower();

#endif /* __NI_TOWER_LIB_H__ */
