/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "../ext/mcuboot/include/security_cnt.h"
#include "../../platform/include/tfm_plat_nv_counters.h"
#include "../../platform/include/tfm_plat_defs.h"
#include <stdint.h>

int32_t security_counter_init(void)
{
    enum tfm_plat_err_t err;

    err = tfm_plat_init_nv_counter();
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return -1;
    }

    return 0;
}

int32_t security_counter_get(uint32_t *security_cnt)
{
    enum tfm_plat_err_t err;

    err = tfm_plat_read_nv_counter(TFM_BOOT_NV_COUNTER_1,
                                   sizeof(*security_cnt),
                                   (uint8_t *)security_cnt);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return -1;
    }

    return 0;
}

int32_t security_counter_update(uint32_t img_security_cnt)
{
    uint32_t security_cnt;
    enum tfm_plat_err_t err;

    err = tfm_plat_read_nv_counter(TFM_BOOT_NV_COUNTER_1,
                                   sizeof(security_cnt),
                                   (uint8_t *)&security_cnt);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return -1;
    }

    while (security_cnt < img_security_cnt) {
        /* NOTE: tfm_plat_increment_nv_counter returns TFM_PLAT_ERR_MAX_VALUE
         *       when the counter reaches its maximum value. The current
         *       implementation treats this condition as an error as, from that
         *       moment onwards, the rollback protection can not be achieved
         *       based on the NV counters.
         */
        err = tfm_plat_increment_nv_counter(TFM_BOOT_NV_COUNTER_1);
        if (err != TFM_PLAT_ERR_SUCCESS) {
            return -1;
        }

        security_cnt++;
    }

    return 0;
}
