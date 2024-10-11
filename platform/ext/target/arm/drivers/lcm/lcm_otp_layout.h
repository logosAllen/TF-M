/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __LCM_OTP_LAYOUT_H__
#define __LCM_OTP_LAYOUT_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct lcm_otp_layout_t {
    volatile uint32_t huk[8];
    volatile uint32_t guk[8];
    volatile uint32_t kp_cm[8];
    volatile uint32_t kce_cm[8];
    volatile uint32_t kp_dm[8];
    volatile uint32_t kce_dm[8];
    volatile uint32_t rotpk[8];
    volatile uint32_t tp_mode_config;
    volatile uint32_t cm_config_1;
    volatile uint32_t cm_config_2;
    volatile uint32_t dm_config;
    volatile uint32_t cm_rma_flag;
    volatile uint32_t dm_rma_flag;
};

#ifdef __cplusplus
}
#endif

#endif /* __LCM_OTP_LAYOUT_H__ */
