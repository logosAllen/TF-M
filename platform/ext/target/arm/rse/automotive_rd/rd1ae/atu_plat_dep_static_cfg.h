/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file atu_plat_dep_static_cfg.h
 * \brief
 */

#ifndef __ATU_PLAT_DEP_STATIC_CFG_H__
#define __ATU_PLAT_DEP_STATIC_CFG_H__

#include "host_atu_base_address.h"
#include "atu_rse_drv.h"

#define PLAT_DEP_STATIC_CFG \
    { \
        .log_addr = HOST_SCP_HDR_ATU_WINDOW_BASE_S, \
        .phys_addr = HOST_SCP_HDR_PHYS_BASE, \
        .size = RSE_IMG_HDR_ATU_WINDOW_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        .log_addr = HOST_SCP_IMG_CODE_BASE_S, \
        .phys_addr = HOST_SCP_PHYS_BASE, \
        .size = HOST_SCP_ATU_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        .log_addr = HOST_SCP_INIT_CTRL_BASE_S, \
        .phys_addr = HOST_SCP_INIT_CTRL_PHYS_BASE, \
        .size = HOST_SCP_INIT_CTRL_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access AP Secure Flash for AP BL2 */ \
        .log_addr = HOST_AP_FLASH_BASE, \
        .phys_addr = HOST_AP_FLASH_PHY_BASE, \
        .size = HOST_AP_FLASH_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access RSE header region for AP BL2 */ \
        .log_addr = HOST_AP_BL2_HDR_ATU_WINDOW_BASE_S, \
        .phys_addr = HOST_AP_BL2_HDR_PHYS_BASE, \
        .size = RSE_IMG_HDR_ATU_WINDOW_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS | \
                        ATU_ROBA_SET_1 << ATU_ATUROBA_AXNSE_OFF | \
                        ATU_ROBA_SET_0 << ATU_ATUROBA_AXPROT1_OFF, \
    }, \
    { \
        /* Configure RSE ATU to access AP BL2 Shared SRAM region */ \
        .log_addr = HOST_AP_BL2_IMG_CODE_BASE_S, \
        .phys_addr = HOST_AP_BL2_PHYS_BASE, \
        .size = HOST_AP_BL2_ATU_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS | \
                        ATU_ROBA_SET_1 << ATU_ATUROBA_AXNSE_OFF | \
                        ATU_ROBA_SET_0 << ATU_ATUROBA_AXPROT1_OFF, \
    }, \
    { \
        /* Configure RSE ATU to access RSE header region for SI CL0 */ \
        .log_addr = HOST_SI_CL0_HDR_ATU_WINDOW_BASE_S, \
        .phys_addr = HOST_SI_CL0_HDR_PHYS_BASE, \
        .size = RSE_IMG_HDR_ATU_WINDOW_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access SI CL0 Shared SRAM region */ \
        .log_addr = HOST_SI_CL0_IMG_CODE_BASE_S, \
        .phys_addr = HOST_SI_CL0_PHYS_BASE, \
        .size = HOST_SI_CL0_ATU_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access RSE header region for SI CL1 */ \
        .log_addr = HOST_SI_CL1_HDR_ATU_WINDOW_BASE_S, \
        .phys_addr = HOST_SI_CL1_HDR_PHYS_BASE, \
        .size = RSE_IMG_HDR_ATU_WINDOW_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access SI CL1 Shared SRAM region */ \
        .log_addr = HOST_SI_CL1_IMG_CODE_BASE_S, \
        .phys_addr = HOST_SI_CL1_PHYS_BASE, \
        .size = HOST_SI_CL1_ATU_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access RSE header region for SI CL2 */ \
        .log_addr = HOST_SI_CL2_HDR_ATU_WINDOW_BASE_S, \
        .phys_addr = HOST_SI_CL2_HDR_PHYS_BASE, \
        .size = RSE_IMG_HDR_ATU_WINDOW_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS, \
    }, \
    { \
        /* Configure RSE ATU to access SI CL2 Shared SRAM region */ \
        .log_addr = HOST_SI_CL2_IMG_CODE_BASE_S, \
        .phys_addr = HOST_SI_CL2_PHYS_BASE, \
        .size = HOST_SI_CL2_ATU_SIZE, \
        .out_bus_attr = ATU_ENCODE_ATTRIBUTES_SECURE_PAS \
    }

 #endif  /* __ATU_PLAT_DEP_STATIC_CFG_H__ */
