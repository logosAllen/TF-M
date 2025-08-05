/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "test_atu_rse_common.h"

struct _atu_reg_map_t regmap;
static const struct atu_dev_cfg_t ATU_DEV_CFG_S_TEST = {.base = (uintptr_t)&regmap};
struct atu_dev_t ATU_DEV_S_TEST = {.cfg = &ATU_DEV_CFG_S_TEST};

/* Set ATU registers to their default reset values */
void set_default_register_values(void)
{
    regmap.atubc = ATU_BC_RESET_VALUE;
    regmap.atuc = ATU_C_RESET_VALUE;
    regmap.atuis = ATU_IS_RESET_VALUE;
    regmap.atuie = ATU_IE_RESET_VALUE;
    regmap.atuic = ATU_IC_RESET_VALUE;
    regmap.atuma = ATU_MA_RESET_VALUE;
    memset(regmap.reserved_0, 0x0u, sizeof(regmap.reserved_0));
    memset(regmap.atursla, 0x0u, sizeof(regmap.atursla));
    memset(regmap.aturela, 0x0u, sizeof(regmap.aturela));
    memset(regmap.aturav_l, 0x0u, sizeof(regmap.aturav_l));
    memset(regmap.aturav_m, 0x0u, sizeof(regmap.aturav_m));
    memset(regmap.aturoba, 0x0u, sizeof(regmap.aturoba));
    memset(regmap.aturgpv, 0x0u, sizeof(regmap.aturgpv));
    memset(regmap.reserved_1, 0x0u, sizeof(regmap.reserved_1));
    regmap.pidr4 = ATU_PIDR4_RESET_VALUE;
    memset(regmap.reserved_2, 0x0u, sizeof(regmap.reserved_2));
    regmap.pidr0 = ATU_PIDR0_RESET_VALUE;
    regmap.pidr1 = ATU_PIDR1_RESET_VALUE;
    regmap.pidr2 = ATU_PIDR2_RESET_VALUE;
    regmap.pidr3 = ATU_PIDR3_RESET_VALUE;
    regmap.cidr0 = ATU_CIDR0_RESET_VALUE;
    regmap.cidr1 = ATU_CIDR1_RESET_VALUE;
    regmap.cidr2 = ATU_CIDR2_RESET_VALUE;
    regmap.cidr3 = ATU_CIDR3_RESET_VALUE;
}
