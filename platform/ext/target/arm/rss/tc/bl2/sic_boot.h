/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file sic_drv.h
 * \brief Driver for Arm Secure Instruction Cache (SIC).
 */

#ifndef __SIC_BOOT_H__
#define __SIC_BOOT_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "boot_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

int sic_boot_init(void);

int sic_boot_pre_load(uint32_t image_id);
int sic_boot_post_load(uint32_t image_id);

int sic_boot_pre_quit(struct boot_arm_vector_table **vt_cpy);

#ifdef __cplusplus
}
#endif

#endif /* __SIC_BOOT_H__ */
