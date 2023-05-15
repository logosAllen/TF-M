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

/* Program PSAM for the platform System Control NI-Tower */
static int32_t program_sysctrl_psam(uint64_t chip_addr_offset)
{
    struct mhu_send_frame_t {
        uint64_t base_0, end_0;
        uint64_t base_1, end_1;
        uint64_t base_2, end_2;
    } mhu_send_frame_rss, mhu_send_frame_scp, mhu_send_frame_mcp;

    switch (chip_addr_offset) {
        case 0x0000000000 :
                mhu_send_frame_rss = (struct mhu_send_frame_t)
                                  {0x000102ACC0000ULL, 0x000102ACCFFFFULL,
                                   0x000202ACC0000ULL, 0x000202ACCFFFFULL,
                                   0x000302ACC0000ULL, 0x000302ACCFFFFULL};
                mhu_send_frame_scp = (struct mhu_send_frame_t)
                                  {0x000102AC00000ULL, 0x000102AC0FFFFULL,
                                   0x000202AC00000ULL, 0x000202AC0FFFFULL,
                                   0x000302AC00000ULL, 0x000302AC0FFFFULL};
                mhu_send_frame_mcp = (struct mhu_send_frame_t)
                                  {0x000102A600000ULL, 0x000102AC6FFFFULL,
                                   0x000202A600000ULL, 0x000202AC6FFFFULL,
                                   0x000302A600000ULL, 0x000302AC6FFFFULL};
                break;
        case 0x1000000000 :
                mhu_send_frame_rss = (struct mhu_send_frame_t)
                                  {0x000002ACC0000ULL, 0x000002ACCFFFFULL,
                                   0x000202ACD0000ULL, 0x000202ACDFFFFULL,
                                   0x000302ACD0000ULL, 0x000302ACDFFFFULL};
                mhu_send_frame_scp = (struct mhu_send_frame_t)
                                  {0x000002AC00000ULL, 0x000002AC0FFFFULL,
                                   0x000202AC10000ULL, 0x000202AC1FFFFULL,
                                   0x000302AC10000ULL, 0x000302AC1FFFFULL};
                mhu_send_frame_mcp = (struct mhu_send_frame_t)
                                  {0x000002AC60000ULL, 0x000002AC6FFFFULL,
                                   0x000202AC60000ULL, 0x000202AC6FFFFULL,
                                   0x000302AC60000ULL, 0x000302AC6FFFFULL};
                break;
        case 0x2000000000 :
                mhu_send_frame_rss = (struct mhu_send_frame_t)
                                  {0x000002AC20000ULL, 0x000002AC2FFFFULL,
                                   0x000102AC20000ULL, 0x000102AC2FFFFULL,
                                   0x000302ACE0000ULL, 0x000302ACEFFFFULL};
                mhu_send_frame_scp = (struct mhu_send_frame_t)
                                  {0x000002AC10000ULL, 0x000002AC1FFFFULL,
                                   0x000102AC10000ULL, 0x000102AC1FFFFULL,
                                   0x000302AC20000ULL, 0x000302AC2FFFFULL};
                mhu_send_frame_mcp = (struct mhu_send_frame_t)
                                  {0x000002AC60000ULL, 0x000002AC6FFFFULL,
                                   0x000102AC60000ULL, 0x000102AC6FFFFULL,
                                   0x000302AC60000ULL, 0x000302AC6FFFFULL};
                break;
        case 0x3000000000 :
                mhu_send_frame_rss = (struct mhu_send_frame_t)
                                  {0x000002ACE0000ULL, 0x000002ACEFFFFULL,
                                   0x000102ACE0000ULL, 0x000102ACEFFFFULL,
                                   0x000202ACE0000ULL, 0x000202ACEFFFFULL};
                mhu_send_frame_scp = (struct mhu_send_frame_t)
                                  {0x000002AC20000ULL, 0x000002AC2FFFFULL,
                                   0x000102AC20000ULL, 0x000102AC2FFFFULL,
                                   0x000202AC20000ULL, 0x000202AC2FFFFULL};
                mhu_send_frame_mcp = (struct mhu_send_frame_t)
                                  {0x000002AC60000ULL, 0x000002AC6FFFFULL,
                                   0x000102AC60000ULL, 0x000102AC6FFFFULL,
                                   0x000202AC60000ULL, 0x000202AC6FFFFULL};
                break;
        default:
                BOOT_LOG_ERR("Chip Address invalid!");
                return 1;
    }

    struct ni_tower_psam_reg_cfg_info rss_main_axis[] = {
        { 0x0000000000000 + chip_addr_offset, 0x000000FFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000020000000 + chip_addr_offset, 0x0000020FFFFFF + chip_addr_offset, SYSCTRL_CONFIG_SPACE_ID },
        { 0x0000021000000 + chip_addr_offset, 0x000002A5AFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A5B0000 + chip_addr_offset, 0x000002A5CFFFF + chip_addr_offset, SYSCTRL_RSM_PMNI_ID     },
        { 0x000002A800000 + chip_addr_offset, 0x000002AC8FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002B100000 + chip_addr_offset, 0x000002B12FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002F000000 + chip_addr_offset, 0x000002F3FFFFF + chip_addr_offset, SYSCTRL_RSM_AMNI_ID     },
        { 0x0000030000000 + chip_addr_offset, 0x0000037FFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000060000000 + chip_addr_offset, 0x00000FFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000100000000 + chip_addr_offset, 0x000013FFFFFFF + chip_addr_offset, SYSCTRL_CMN_PMNI_ID     },
        { 0x0000180000000 + chip_addr_offset, 0x00001BFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000200000000 + chip_addr_offset, 0x000023FFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000280000000 + chip_addr_offset, 0x00002DFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000300000000 + chip_addr_offset, 0x0000307FFFFFF + chip_addr_offset, SYSCTRL_TCU_PMNI_ID     },
        { 0x0000400000000 + chip_addr_offset, 0x00007FFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_rss.base_0,          mhu_send_frame_rss.end_0,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_rss.base_1,          mhu_send_frame_rss.end_1,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_rss.base_2,          mhu_send_frame_rss.end_2,           SYSCTRL_APP_AMNI_ID     },
        { 0x0004000000000,                    0x0FFFFFFFFFFFF,                    SYSCTRL_APP_AMNI_ID     },
        { 0x1000000000000,                    0x10000FFFFFFFF,                    SYSCTRL_RSS_SCP_AMNI_ID },
        { 0x2000000000000,                    0x20000FFFFFFFF,                    SYSCTRL_RSS_MCP_AMNI_ID }
    };

    struct ni_tower_psam_reg_cfg_info scp_axis[] = {
        { 0x0000000000000 + chip_addr_offset, 0x000000FFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000020000000 + chip_addr_offset, 0x0000020FFFFFF + chip_addr_offset, SYSCTRL_CONFIG_SPACE_ID },
        { 0x000002A430000 + chip_addr_offset, 0x000002A43FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A4A0000 + chip_addr_offset, 0x000002A4AFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A5B0000 + chip_addr_offset, 0x000002A60FFFF + chip_addr_offset, SYSCTRL_RSM_PMNI_ID     },
        { 0x000002A800000 + chip_addr_offset, 0x000002A80FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002F000000 + chip_addr_offset, 0x000002F3FFFFF + chip_addr_offset, SYSCTRL_RSM_AMNI_ID     },
        { 0x0000100000000 + chip_addr_offset, 0x000013FFFFFFF + chip_addr_offset, SYSCTRL_CMN_PMNI_ID     },
        { 0x0000180000000 + chip_addr_offset, 0x00001BFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000200000000 + chip_addr_offset, 0x000023FFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000280000000 + chip_addr_offset, 0x00002DFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000300000000 + chip_addr_offset, 0x0000307FFFFFF + chip_addr_offset, SYSCTRL_TCU_PMNI_ID     },
        { 0x0000400000000 + chip_addr_offset, 0x00007FFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_scp.base_0,          mhu_send_frame_scp.end_0,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_scp.base_1,          mhu_send_frame_scp.end_1,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_scp.base_2,          mhu_send_frame_scp.end_2,           SYSCTRL_APP_AMNI_ID     },
        { 0x0004000000000 + chip_addr_offset, 0x0FFFFFFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
    };

    struct ni_tower_psam_reg_cfg_info mcp_axis[] = {
        { 0x0000000000000 + chip_addr_offset, 0x0000000FFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A430000 + chip_addr_offset, 0x000002A43FFFF + chip_addr_offset, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002A440000 + chip_addr_offset, 0x000002A49FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A4A0000 + chip_addr_offset, 0x000002A4AFFFF + chip_addr_offset, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002A4B0000 + chip_addr_offset, 0x000002A5AFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A5B0000 + chip_addr_offset, 0x000002A60FFFF + chip_addr_offset, SYSCTRL_RSM_PMNI_ID     },
        { 0x000002A610000 + chip_addr_offset, 0x000002A7FFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002A800000 + chip_addr_offset, 0x000002A80FFFF + chip_addr_offset, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002A810000 + chip_addr_offset, 0x000002AC5FFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002AC90000 + chip_addr_offset, 0x000002EFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x000002F000000 + chip_addr_offset, 0x000002F3FFFFF + chip_addr_offset, SYSCTRL_RSM_AMNI_ID     },
        { 0x0000100000000 + chip_addr_offset, 0x000013FFFFFFF + chip_addr_offset, SYSCTRL_CMN_PMNI_ID     },
        { 0x0000180000000 + chip_addr_offset, 0x00001BFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000200000000 + chip_addr_offset, 0x000023FFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000280000000 + chip_addr_offset, 0x00002DFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { 0x0000300000000 + chip_addr_offset, 0x0000307FFFFFF + chip_addr_offset, SYSCTRL_TCU_PMNI_ID     },
        { 0x0000400000000 + chip_addr_offset, 0x00007FFFFFFFF + chip_addr_offset, SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_mcp.base_0,          mhu_send_frame_mcp.end_0,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_mcp.base_1,          mhu_send_frame_mcp.end_1,           SYSCTRL_APP_AMNI_ID     },
        { mhu_send_frame_mcp.base_2,          mhu_send_frame_mcp.end_2,           SYSCTRL_APP_AMNI_ID     },
        { 0x0004000000000,                    0x0FFFFFFFFFFFF,                    SYSCTRL_APP_AMNI_ID     },
    };

    struct ni_tower_psam_reg_cfg_info app_axis[] = {
        { 0x000002A430000, 0x000002A60FFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002A800000, 0x000002A83FFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002A900000, 0x000002A95FFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002AA00000, 0x000002AA5FFFF, SYSCTRL_APP_MCP_AMNI_ID },
        { 0x000002AB00000, 0x000002AB7FFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002AC00000, 0x000002AC2FFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002AC60000, 0x000002AC8FFFF, SYSCTRL_APP_MCP_AMNI_ID },
        { 0x000002ACC0000, 0x000002ACEFFFF, SYSCTRL_APP_SCP_AMNI_ID },
        { 0x000002B100000, 0x000002B12FFFF, SYSCTRL_APP_SCP_AMNI_ID },
    };

    struct ni_tower_psam_reg_cfg_info lcp_axis[] = {
        { 0x0000000000000, 0x00000FFFFFFFF, SYSCTRL_LCP_SCP_AMNI_ID },
    };

    struct ni_tower_psam_reg_cfg_info rss_scp_axis[] = {
        { 0x0000000000000, 0x00000001FFFFF, SYSCTRL_LCP_AMNI_ID },
    };

    struct ni_tower_psam_cfgs psam_table[] = {
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_RSS_MAIN_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(rss_main_axis),
            .regions = rss_main_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_SCP_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(scp_axis),
            .regions = scp_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_MCP_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(mcp_axis),
            .regions = mcp_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_APP_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(app_axis),
            .regions = app_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_LCP_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(lcp_axis),
            .regions = lcp_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_RSS_SCP_ASNI_ID,
            .nh_region_count = ARRAY_SIZE(rss_scp_axis),
            .regions = rss_scp_axis,
        },
    };

    if (ni_tower_program_psam_table(&SYSCTRL_NI_TOWER_DEV, psam_table,
                                                    ARRAY_SIZE(psam_table)) !=
        0) {
        return 1;
    }

    BOOT_LOG_INF("BL2: System Control Block PSAM programming done");

    return 0;
}

/* Program APU for the platform System Control NI-Tower */
static int32_t program_sysctrl_apu(int64_t chip_addr_offset)
{
    struct ni_tower_apu_reg_cfg_info mcp_axis[] = {
        INIT_APU_REGION( 0x00002A430000, 0x00002A43FFFF, NI_T_ROOT_RW  ),
    };

    struct ni_tower_apu_reg_cfg_info app_axis[] = {
        INIT_APU_REGION( 0x00002A430000, 0x00002A43FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002A440000, 0x00002A45FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002A460000, 0x00002A46FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002A470000, 0x00002A47FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002A480000, 0x00002A48FFFF, NI_T_SEC_RW                  ),
        INIT_APU_REGION( 0x00002A490000, 0x00002A49FFFF, NI_T_SEC_RW                  ),
        INIT_APU_REGION( 0x00002A4A0000, 0x00002A93FFFF, NI_T_SEC_RW | NI_T_ROOT_RW   ),
        INIT_APU_REGION( 0x00002A940000, 0x00002A95FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002A960000, 0x00002AA2FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002AA30000, 0x00002AA3FFFF, NI_T_SEC_RW                  ),
        INIT_APU_REGION( 0x00002AA40000, 0x00002AA5FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002AA60000, 0x00002AB3FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002AB40000, 0x00002AB5FFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002AB60000, 0x00002AB7FFFF, NI_T_ROOT_RW | NI_T_REALM_RW ),
        INIT_APU_REGION( 0x00002AB80000, 0x00002ABFFFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002AC00000, 0x00002ACEFFFF, NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x00002ACF0000, 0x00002B09FFFF, NI_T_ALL_PERM                ),
        INIT_APU_REGION( 0x00002B100000, 0x00002B12FFFF, NI_T_ROOT_RW                 ),
    };

    /* Shared RAM between RSS, SCP and MCP */
    struct ni_tower_apu_reg_cfg_info rsm_axim[] = {
        INIT_APU_REGION( 0x00002F000000 + chip_addr_offset, 0x00002F2FFFFF + chip_addr_offset, NI_T_ALL_PERM ),
    };

    /*
     * ECC Error record register block for Shared RAM between RSS, SCP and
     * MCP
     */
    struct ni_tower_apu_reg_cfg_info rsm_apbm[] = {
        INIT_APU_REGION( 0x00002A5B0000 + chip_addr_offset, 0x00002A5BFFFF + chip_addr_offset, NI_T_SEC_RW | NI_T_ROOT_RW ),
        INIT_APU_REGION( 0x00002A5C0000 + chip_addr_offset, 0x00002A5CFFFF + chip_addr_offset, NI_T_ALL_PERM              ),
        INIT_APU_REGION( 0x00002A5D0000 + chip_addr_offset, 0x00002A5DFFFF + chip_addr_offset, NI_T_SEC_RW | NI_T_ROOT_RW ),
        INIT_APU_REGION( 0x00002A5E0000 + chip_addr_offset, 0x00002A5EFFFF + chip_addr_offset, NI_T_ALL_PERM              ),
        INIT_APU_REGION( 0x00002A5F0000 + chip_addr_offset, 0x00002A5FFFFF + chip_addr_offset, NI_T_SEC_RW | NI_T_ROOT_RW ),
        INIT_APU_REGION( 0x00002A600000 + chip_addr_offset, 0x00002A60FFFF + chip_addr_offset, NI_T_ALL_PERM              ),
    };

    struct ni_tower_apu_reg_cfg_info lcp_axim[] = {
        INIT_APU_REGION( 0x000000, 0x02FFFF, NI_T_SEC_RW | NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x030000, 0x05FFFF, NI_T_SEC_RW                                ),
        INIT_APU_REGION( 0x060000, 0x18FFFF, NI_T_SEC_RW | NI_T_ROOT_RW                 ),
        INIT_APU_REGION( 0x190000, 0x19FFFF, NI_T_N_SEC_RW | NI_T_SEC_RW | NI_T_ROOT_RW ),
        INIT_APU_REGION( 0x1A0000, 0x1FFFFF, NI_T_SEC_RW | NI_T_ROOT_RW                 ),
    };

    struct ni_tower_apu_reg_cfg_info lcp_axis[] = {
        INIT_APU_REGION( 0x000000000000, 0xFFFFFFFFFFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_reg_cfg_info rss_scp_axim[] = {
        INIT_APU_REGION( 0x1000000000000, 0x10000FFFFFFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_reg_cfg_info rss_mcp_axim[] = {
        INIT_APU_REGION( 0x2000000000000, 0x20000FFFFFFFF, NI_T_ALL_PERM ),
    };

    struct ni_tower_apu_cfgs apu_table[] = {
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_MCP_ASNI_ID,
            .region_count = ARRAY_SIZE(mcp_axis),
            .regions = mcp_axis,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_APP_ASNI_ID,
            .region_count = ARRAY_SIZE(app_axis),
            .regions = app_axis,
        },
        {
            .component_node_type = NI_TOWER_AMNI,
            .component_node_id = SYSCTRL_RSM_AMNI_ID,
            .region_count = ARRAY_SIZE(rsm_axim),
            .regions = rsm_axim,
        },
        {
            .component_node_type = NI_TOWER_PMNI,
            .component_node_id = SYSCTRL_RSM_PMNI_ID,
            .region_count = ARRAY_SIZE(rsm_apbm),
            .regions = rsm_apbm,
        },
        {
            .component_node_type = NI_TOWER_AMNI,
            .component_node_id = SYSCTRL_LCP_AMNI_ID,
            .region_count = ARRAY_SIZE(lcp_axim),
            .regions = lcp_axim,
        },
        {
            .component_node_type = NI_TOWER_ASNI,
            .component_node_id = SYSCTRL_LCP_ASNI_ID,
            .region_count = ARRAY_SIZE(lcp_axis),
            .regions = lcp_axis,
        },
        {
            .component_node_type = NI_TOWER_AMNI,
            .component_node_id = SYSCTRL_RSS_SCP_AMNI_ID,
            .region_count = ARRAY_SIZE(rss_scp_axim),
            .regions = rss_scp_axim,
        },
        {
            .component_node_type = NI_TOWER_AMNI,
            .component_node_id = SYSCTRL_RSS_MCP_AMNI_ID,
            .region_count = ARRAY_SIZE(rss_mcp_axim),
            .regions = rss_mcp_axim,
        },
    };

    if (ni_tower_program_apu_table(&SYSCTRL_NI_TOWER_DEV, apu_table,
                                                    ARRAY_SIZE(apu_table)) !=
        NI_TOWER_SUCCESS) {
        return 1;
    }

    BOOT_LOG_INF("BL2: System Control Block APU programming done");

    return 0;
}

int32_t program_sysctrl_ni_tower(uint64_t chip_addr_offset)
{
    return (program_sysctrl_psam(chip_addr_offset) ||
            program_sysctrl_apu(chip_addr_offset));
}
