/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */


#include "dcsu_hal.h"

#include "device_definition.h"
#include "rse_soc_uid.h"
#include "rse_otp_dev.h"

static enum dcsu_rx_msg_error_t rse_dcsu_hal_error_mapping(uint32_t err)
{
    switch (err) {
    case TFM_PLAT_ERR_SOC_UID_NOT_GENERATED:
        return DCSU_RX_MSG_ERROR_SOC_UID_NOT_GENERATED;
    case LCM_ERROR_OTP_WRITE_INVALID_WRITE:
        return DCSU_RX_MSG_ERROR_OTP_ALREADY_WRITTEN;
    case LCM_ERROR_OTP_WRITE_WRITE_VERIFY_FAIL:
        return DCSU_RX_MSG_ERROR_OTP_WRITE_FAILED;
    case LCM_ERROR_OTP_WRITE_INVALID_ALIGNMENT:
        return DCSU_RX_MSG_ERROR_OFFSET_INVALID;
    default:
        return DCSU_RX_MSG_ERROR_GENERIC_ERROR;
    }
}

#ifdef RSE_OTP_HAS_SOC_AREA
enum dcsu_rx_msg_error_t dcsu_hal_generate_soc_unique_id(void)
{
    return rse_dcsu_hal_error_mapping(rse_generate_soc_uid());
}

enum dcsu_rx_msg_error_t dcsu_hal_write_soc_area(uint32_t soc_area_offset, uint32_t *data,
                                                 size_t data_size)
{
    enum lcm_error_t lcm_err;

    if (data_size > RSE_OTP_SOC_RESERVED_SIZE ||
        soc_area_offset > RSE_OTP_SOC_RESERVED_SIZE - data_size) {
        return DCSU_RX_MSG_ERROR_OFFSET_TOO_LARGE;
    }

    if (soc_area_offset < (offsetof(struct rse_otp_soc_area_t, unique_id) +
                           sizeof(P_RSE_OTP_SOC->unique_id))) {
        return DCSU_RX_MSG_ERROR_OFFSET_INVALID;
    }

    lcm_err = lcm_otp_write(&LCM_DEV_S, soc_area_info.offset + soc_area_offset,
                            data_size, (uint8_t *)data);
    return rse_dcsu_hal_error_mapping(lcm_err);
}

enum dcsu_rx_msg_error_t dcsu_hal_compute_integrity_check_soc_area()
{
    return rse_dcsu_hal_error_mapping(rse_lock_soc_uid());
}
#endif /* RSE_OTP_HAS_SOC_AREA */
