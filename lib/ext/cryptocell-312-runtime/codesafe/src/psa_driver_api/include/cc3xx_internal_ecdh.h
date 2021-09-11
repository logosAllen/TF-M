/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_INTERNAL_ECDH_H
#define CC3XX_INTERNAL_ECDH_H

#include "psa/crypto.h"

#include "cc_ecpki_types.h"

typedef struct cc3xx_ecdh_context_t {
    CCEcpkiDomainID_t domain_id;
    CCEcpkiUserPrivKey_t priv_key;
    CCEcpkiUserPublKey_t publ_key;
} cc3xx_ecdh_context_t;

/**
 * @brief   Calculate a shared secret value using an ECDH context
 *
 * @param[in]  ctx         ECDH context
 * @param[out] secret      Shared secret value
 * @param[out] secret_size Shared secret value size
 *
 * @retval PSA_SUCCESS
 * @retval PSA_ERROR_NOT_SUPPORTED
 * @retval PSA_ERROR_INVALID_ARGUMENT
 */
psa_status_t cc3xx_ecdh_calc_secret(
        cc3xx_ecdh_context_t *ctx,
        uint8_t *secret, size_t *secret_size);

#endif /* CC3XX_INTERNAL_ECDH_H */
