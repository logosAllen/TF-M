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

#ifndef __HOST_FLASH_ATU_H__
#define __HOST_FLASH_ATU_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

int host_flash_atu_pre_load(uint32_t image_id);
int host_flash_atu_post_load(uint32_t image_id);

#ifdef __cplusplus
}
#endif

#endif /* __HOST_FLASH_ATU_H__ */
