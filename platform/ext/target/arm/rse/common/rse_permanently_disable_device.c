/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */


#include "rse_permanently_disable_device.h"

#include "tfm_plat_otp.h"

#include <assert.h>

enum tfm_plat_err_t rse_permanently_disable_device(
                    enum rse_permanently_disable_device_error_code fatal_error)
{
    uint32_t device_status;
    enum tfm_plat_err_t err;

    assert(fatal_error != 0);

    err = tfm_plat_otp_read(PLAT_OTP_ID_DEVICE_STATUS, sizeof(device_status),
                            (uint8_t *)&device_status);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    device_status |= (fatal_error & 0xFFFF) << 16;

    return tfm_plat_otp_write(PLAT_OTP_ID_DEVICE_STATUS, sizeof(device_status),
                              (uint8_t *)&device_status);
}
