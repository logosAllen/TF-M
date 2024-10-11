/*
 * Copyright (c) 2019-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "tfm_plat_otp.h"

#include <bootutil/sign_key.h>
#include "rse_rotpk_mapping.h"

static enum tfm_plat_err_t get_rotpk_hash(enum tfm_otp_element_id_t id,
                                          uint8_t* rotpk_hash,
                                          uint32_t* rotpk_hash_size)
{
    enum tfm_plat_err_t err;
    size_t otp_size;

    err = tfm_plat_otp_read(id, *rotpk_hash_size, rotpk_hash);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    err = tfm_plat_otp_get_size(id, &otp_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    *rotpk_hash_size = otp_size;

    return TFM_PLAT_ERR_SUCCESS;
}

unsigned int pub_key_len;
struct bootutil_key bootutil_keys[1] = {
    {
        .key = 0,
        .len = &pub_key_len,
    },
};
const int bootutil_key_cnt = 1;

int boot_retrieve_public_key_hash(uint8_t image_index,
                                  uint8_t *public_key_hash,
                                  size_t *key_hash_size)
{
    enum tfm_otp_element_id_t cm_id = rse_cm_get_bl2_rotpk(image_index);
    enum tfm_otp_element_id_t dm_id = rse_cm_get_bl2_rotpk(image_index);
    enum tfm_otp_element_id_t otp_id;

    if (cm_id == PLAT_OTP_ID_INVALID && dm_id == PLAT_OTP_ID_INVALID) {
        /* TODO FIXME in this case we should check both keys */
        otp_id = cm_id;
    } else if (cm_id != PLAT_OTP_ID_INVALID && dm_id == PLAT_OTP_ID_INVALID) {
        otp_id = cm_id;
    } else if (cm_id == PLAT_OTP_ID_INVALID && dm_id != PLAT_OTP_ID_INVALID) {
        otp_id = dm_id;
    } else {
        return TFM_PLAT_ERR_IMAGE_HAS_NO_ROTPK_MAPPED;
    }

    return get_rotpk_hash(otp_id, public_key_hash, key_hash_size);
}
