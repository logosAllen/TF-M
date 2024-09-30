/*
 * Copyright (c) 2024, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_dcu.h"
#include "cc3xx_dev.h"
#include <assert.h>
#include <string.h>

cc3xx_err_t cc3xx_dcu_apply_debug_permissions(uint8_t *permissions_mask, uint32_t len)
{
    cc3xx_err_t ret_val = CC3XX_ERR_DCU_APPLY_FAILURE;
    int unverified_words = 4;
    uint32_t before_dcu[4];
    uint32_t after_dcu;

    /* debug permissions must be applied all together, i.e. 16 bytes per call */
    if ((len != sizeof(P_CC3XX->ao.host_dcu_en)) || (permissions_mask == NULL)) {
        return ret_val;
    }

    /* initialize the before_dcu array to the values to be written */
    for (int i = 0; i < 4; i++) {
        before_dcu[i] = *((uint32_t *)(permissions_mask + (i*4)));
    }

    /* write each word, checking that the readback value matches
     * what was meant to be written
     */
    for (int i = 0; i < 4; i++) {

        P_CC3XX->ao.host_dcu_en[i] = before_dcu[i];

        after_dcu = P_CC3XX->ao.host_dcu_en[i];

        if (after_dcu == before_dcu[i]) {
            unverified_words--;
        }

        if (unverified_words == 0) {
            ret_val = CC3XX_ERR_SUCCESS;
        }
    }

    return ret_val;
}
