/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_OTP_DEV_H__
#define __RSE_OTP_DEV_H__

#include "device_definition.h"
#include "rse_otp_layout.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef RSE_OTP_HAS_CM_AREA
extern struct rse_otp_area_info_t cm_area_info;
#endif
#ifdef RSE_OTP_HAS_BL1_2
extern struct rse_otp_area_info_t bl1_2_area_info;
#endif
#ifdef RSE_OTP_HAS_DM_AREA
extern struct rse_otp_area_info_t dm_area_info;
#endif
#ifdef RSE_OTP_HAS_DYNAMIC_AREA
extern struct rse_otp_area_info_t dynamic_area_info;
#endif
#ifdef RSE_OTP_HAS_DO_AREA
extern struct rse_otp_area_info_t do_area_info;
extern struct rse_otp_area_info_t current_do_area_info;
#endif
#ifdef RSE_OTP_HAS_SOC_AREA
extern struct rse_otp_area_info_t soc_area_info;
#endif

#define OTP_BASE_S (LCM_BASE_S + 0x1000)

#define OTP_OFFSET(x) (((uintptr_t)&x) - OTP_BASE_S)

#define P_RSE_OTP_HEADER  ((volatile struct rse_otp_header_area_t *)(OTP_BASE_S))
#define P_RSE_OTP_CM      ((volatile struct rse_otp_cm_area_t *)(OTP_BASE_S + cm_area_info.offset))
#define P_RSE_OTP_BL1_2   ((volatile struct rse_otp_bl1_2_area_t *)(OTP_BASE_S + bl1_2_area_info.offset))
#define P_RSE_OTP_DM      ((volatile struct rse_otp_dm_area_t *)(OTP_BASE_S + dm_area_info.offset))
#define P_RSE_OTP_DYNAMIC ((volatile struct rse_otp_dynamic_area_t *)(OTP_BASE_S + dynamic_area_info.offset))
#define P_RSE_OTP_DO      ((volatile struct rse_otp_do_area_t *)(OTP_BASE_S + do_area_info.offset))
#define P_RSE_OTP_DO_CURRENT ((volatile struct rse_otp_do_data_t *)(OTP_BASE_S + current_do_area_info.offset))
#define P_RSE_OTP_SOC     ((volatile struct rse_otp_soc_area_t *)(OTP_BASE_S + soc_area_info.offset))

#ifdef __cplusplus
}
#endif

#endif /* __RSE_OTP_DEV_H__ */
