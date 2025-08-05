/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef _TEST_ATU_RSE_COMMON_H_
#define _TEST_ATU_RSE_COMMON_H_

#include "atu_rse_drv.h"

/* Dummy logical and physical addresses */
#define ATU_DUMMY_SLOT_LOG_ADDR 0x70000000
#define ATU_DUMMY_SLOT_PHY_ADDR 0x80000000
#define ATU_DUMMY_SLOT_SIZE 0x4000
#define ATU_DUMMY_OFFSET 0x1000000
#define ATU_SEC_OUT_ATTR (ATU_ROBA_SET_0 << ATU_ATUROBA_AXPROT1_OFF)
#define ATU_NONSEC_OUT_ATTR (ATU_ROBA_SET_1 << ATU_ATUROBA_AXPROT1_OFF)

#define NUM_REGIONS 32
#define PAGE_SIZE 8192

/*
 * RSE ATU build configuration values (atubc):
 *  ATUNTR  = 0x5 -> 32 translation regions
 *  ATUPS   = 0xD -> 8192 byte page size
 *  ATUPAW  = 0x5 -> 52 bit physical address width
 */
#define ATU_BC_RESET_VALUE 0x5D5u   /* Build configuration register */
#define ATU_C_RESET_VALUE 0x0u      /* Configuration register */
#define ATU_IS_RESET_VALUE 0x0u     /* Interrupt status register */
#define ATU_IE_RESET_VALUE 0x1u     /* Interrupt enable register */
#define ATU_IC_RESET_VALUE 0x0u     /* Interrupt clear register */
#define ATU_MA_RESET_VALUE 0x0u     /* Mismatched address register */
#define ATU_PIDR0_RESET_VALUE 0xC0u /* Peripheral ID 0 register */
#define ATU_PIDR1_RESET_VALUE 0xB3u /* Peripheral ID 1 register */
#define ATU_PIDR2_RESET_VALUE 0xBu  /* Peripheral ID 2 register */
#define ATU_PIDR3_RESET_VALUE 0x0u  /* Peripheral ID 3 register */
#define ATU_PIDR4_RESET_VALUE 0x4u  /* Peripheral ID 4 register */
#define ATU_CIDR0_RESET_VALUE 0xDu  /* Component ID 0 register */
#define ATU_CIDR1_RESET_VALUE 0xF0u /* Component ID 1 register */
#define ATU_CIDR2_RESET_VALUE 0x5u  /* Component ID 2 register */
#define ATU_CIDR3_RESET_VALUE 0xB1u /* Component ID 3 register */

extern struct _atu_reg_map_t regmap;
extern struct atu_dev_t ATU_DEV_S_TEST;

void set_default_register_values(void);

#endif /* _TEST_ATU_RSE_COMMON_H_ */
