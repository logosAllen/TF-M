/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_internal_ecdh.h"
#include <cc_ecpki_dh.h>
#include <cc_pal_log.h>
#include <cc_pal_mem.h>

psa_status_t cc3xx_ecdh_calc_secret(
        cc3xx_ecdh_context_t *ctx,
        uint8_t *secret, size_t *secret_size)
{
    CCError_t Error = CC_OK;
    CCEcdhTempData_t TempData;

    if (NULL == ctx || NULL == secret || NULL == secret_size) {
        CC_PAL_LOG_ERR("Null pointer exception\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    Error = CC_EcdhSvdpDh(&ctx->publ_key,
                          &ctx->priv_key,
                          secret,
                          secret_size,
                          &TempData);
    if (Error != CC_OK) {
        CC_PAL_LOG_ERR("Error calculating shared secret value\n");
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    return PSA_SUCCESS;
}
