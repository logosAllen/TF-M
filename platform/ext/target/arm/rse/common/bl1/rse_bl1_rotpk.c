/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "region_defs.h"
#include "tfm_plat_otp.h"
#include "tfm_plat_nv_counters.h"
#include "rse_rotpk_mapping.h"
#include "fatal_error.h"

#ifdef TEST_BL1_1
extern uint8_t tfm_bl1_key_test_1_buf[];
extern uint8_t tfm_bl1_key_test_2_buf[];
#endif /* TEST_BL1_1 */

static enum tfm_plat_err_t read_bl1_rotpk(uint8_t *key_buf)
{
    enum tfm_otp_element_id_t cm_id = rse_cm_get_bl1_rotpk();
    enum tfm_otp_element_id_t dm_id = rse_cm_get_bl1_rotpk();
    enum tfm_otp_element_id_t otp_id;

    if (cm_id != PLAT_OTP_ID_INVALID && dm_id != PLAT_OTP_ID_INVALID) {
        /* TODO FIXME in this case we should check both keys */
        otp_id = cm_id;
    } else if (cm_id != PLAT_OTP_ID_INVALID && dm_id == PLAT_OTP_ID_INVALID) {
        otp_id = cm_id;
    } else if (cm_id == PLAT_OTP_ID_INVALID && dm_id != PLAT_OTP_ID_INVALID) {
        otp_id = dm_id;
    } else {
        FATAL_ERR(TFM_PLAT_ERR_IMAGE_HAS_NO_ROTPK_MAPPED);
        return TFM_PLAT_ERR_IMAGE_HAS_NO_ROTPK_MAPPED;
    }

    return tfm_plat_otp_read(otp_id, 56, key_buf);
}

fih_int bl1_otp_read_key(enum tfm_bl1_key_id_t key_id, uint8_t *key_buf)
{
    fih_int fih_rc;
    enum tfm_plat_err_t plat_err;

    switch (key_id) {
    case TFM_BL1_KEY_ROTPK_0:
        plat_err = read_bl1_rotpk(key_buf);
        fih_rc = fih_int_encode_zero_equality(plat_err);
        break;
    default:
        FIH_RET(FIH_FAILURE);
    }

    FIH_RET(fih_rc);
}
