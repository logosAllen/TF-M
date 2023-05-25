/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "bootutil/bootutil_log.h"
#include "host_device_definition.h"
#include "ni_tower_lib.h"

#include <stddef.h>

static int32_t program_periph_apu()
{
    /* RAM APU */
    struct ni_tower_apu_reg_cfg_info ram_axim[] = {
        INIT_APU_REGION( 0x0000000000, 0x0007FFFFFF, NI_T_ROOT_RW | NI_T_SEC_RW ),
    };

    /* UART APUs */
    struct ni_tower_apu_reg_cfg_info nsuart0_apbm[] = {
        INIT_APU_REGION( 0x002A400000, 0x002A40FFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_reg_cfg_info secuart_apbm[] = {
        INIT_APU_REGION( 0x002A410000, 0x002A41FFFF, NI_T_ROOT_RW | NI_T_SEC_RW ),
    };

    struct ni_tower_apu_reg_cfg_info nsuart1_apbm[] = {
        INIT_APU_REGION( 0x002A420000, 0x002A42FFFF, NI_T_REALM_RW ),
    };

    /* WDOG APUs */
    struct ni_tower_apu_reg_cfg_info nsgenwdog_apbm[] = {
        INIT_APU_REGION( 0x002A440000, 0x002A44FFFF, NI_T_ALL_PERM ),
        INIT_APU_REGION( 0x002A450000, 0x002A45FFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_reg_cfg_info rootgenwdog_apbm[] = {
        INIT_APU_REGION( 0x002A460000, 0x002A46FFFF, NI_T_ROOT_RW ),
        INIT_APU_REGION( 0x002A470000, 0x002A47FFFF, NI_T_ROOT_RW ),
    };

    struct ni_tower_apu_reg_cfg_info secgenwdog_apbm[] = {
        INIT_APU_REGION( 0x002A480000, 0x002A48FFFF, NI_T_ROOT_RW | NI_T_SEC_RW ),
        INIT_APU_REGION( 0x002A490000, 0x002A49FFFF, NI_T_ROOT_RW | NI_T_SEC_RW ),
    };

    /* ECCREG APU */
    struct ni_tower_apu_reg_cfg_info eccreg_apbm[] = {
        INIT_APU_REGION( 0x002A4B0000, 0x002A4BFFFF, NI_T_ROOT_RW | NI_T_SEC_RW   ),
        INIT_APU_REGION( 0x002A4C0000, 0x002A4CFFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x002A4D0000, 0x002A4DFFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x002A4E0000, 0x002A4EFFFF, NI_T_REALM_RW ),
        INIT_APU_REGION( 0x002A4F0000, 0x002A4FFFFF, NI_T_ROOT_RW | NI_T_SEC_RW   ),
        INIT_APU_REGION( 0x002A500000, 0x002A50FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x002A510000, 0x002A51FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x002A520000, 0x002A52FFFF, NI_T_REALM_RW ),
        INIT_APU_REGION( 0x002A530000, 0x002A53FFFF, NI_T_ROOT_RW | NI_T_SEC_RW   ),
        INIT_APU_REGION( 0x002A540000, 0x002A54FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x002A550000, 0x002A55FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x002A560000, 0x002A56FFFF, NI_T_REALM_RW ),
        INIT_APU_REGION( 0x002A570000, 0x002A57FFFF, NI_T_ROOT_RW | NI_T_SEC_RW   ),
        INIT_APU_REGION( 0x002A580000, 0x002A58FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x002A590000, 0x002A59FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x002A5A0000, 0x002A5AFFFF, NI_T_REALM_RW ),
    };

    /* GTIMER APUs */
    struct ni_tower_apu_reg_cfg_info gtimerctrl_apbm[] = {
        INIT_APU_REGION( 0x002A810000, 0x002A81FFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_reg_cfg_info secgtimer_apbm[] = {
        INIT_APU_REGION( 0x002A820000, 0x002A82FFFF, NI_T_ROOT_RW | NI_T_SEC_RW ),
    };

    struct ni_tower_apu_reg_cfg_info nsgtimer_apbm[] = {
        INIT_APU_REGION( 0x002A830000, 0x002A83FFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_cfgs apu_table[] = {
        {
            .component_node_type = NI_TOWER_AMNI,
            .component_node_id = PERIPH_RAM_AMNI_ID,
            .region_count = ARRAY_SIZE(ram_axim),
            .regions = ram_axim,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_NSUART0_PMNI_ID,
            .region_count = ARRAY_SIZE(nsuart0_apbm),
            .regions = nsuart0_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_SECUART_PMNI_ID,
            .region_count = ARRAY_SIZE(secuart_apbm),
            .regions = secuart_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_NSUART1_PMNI_ID,
            .region_count = ARRAY_SIZE(nsuart1_apbm),
            .regions = nsuart1_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_NSGENWDOG_PMNI_ID,
            .region_count = ARRAY_SIZE(nsgenwdog_apbm),
            .regions = nsgenwdog_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_ROOTGENWDOG_PMNI_ID,
            .region_count = ARRAY_SIZE(rootgenwdog_apbm),
            .regions = rootgenwdog_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_SECGENWDOG_PMNI_ID,
            .region_count = ARRAY_SIZE(secgenwdog_apbm),
            .regions = secgenwdog_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_ECCREG_PMNI_ID,
            .region_count = ARRAY_SIZE(eccreg_apbm),
            .regions = eccreg_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_GTIMERCTRL_PMNI_ID,
            .region_count = ARRAY_SIZE(gtimerctrl_apbm),
            .regions = gtimerctrl_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_SECGTIMER_PMNI_ID,
            .region_count = ARRAY_SIZE(secgtimer_apbm),
            .regions = secgtimer_apbm,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = PERIPH_NSGTIMER_PMNI_ID,
            .region_count = ARRAY_SIZE(nsgtimer_apbm),
            .regions = nsgtimer_apbm,
        },
    };

    if (ni_tower_program_apu_table(&PERIPH_NI_TOWER_DEV, apu_table,
                                   ARRAY_SIZE(apu_table)) !=
        NI_TOWER_SUCCESS) {
        return 1;
    }

    BOOT_LOG_INF("BL2: Peripheral Block APU programming done");

    return 0;
}

int32_t program_periph_ni_tower()
{
    return program_periph_apu();
}
