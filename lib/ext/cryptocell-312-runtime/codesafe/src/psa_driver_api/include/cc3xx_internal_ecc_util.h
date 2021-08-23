/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_PSA_DRIVER_ECC_UTIL_H
#define CC3XX_PSA_DRIVER_ECC_UTIL_H

#include "psa/crypto.h"

#include "cc_common.h"
#include "cc_pal_abort.h"
#include "cc_pal_mem.h"
#include "cc_pal_types.h"

#include "cc_ecpki_build.h"
#include "cc_ecpki_domain.h"
#include "cc_ecpki_ecdsa.h"
#include "cc_ecpki_error.h"
#include "cc_ecpki_kg.h"
#include "cc_ecpki_local.h"
#include "pka_ec_wrst.h"

psa_status_t cc3xx_ecc_cc_error_to_psa_error(CCError_t cc_error);

psa_status_t cc3xx_ecc_psa_domain_to_cc_domain(psa_key_type_t key_type,
                                               psa_key_bits_t key_bits,
                                               CCEcpkiDomainID_t *domain_id);

psa_status_t cc3xx_ecc_cc_priv_to_cc_publ(CCEcpkiUserPrivKey_t *pUserPrivKey,
                                          CCEcpkiUserPublKey_t *pUserPublKey);

psa_status_t cc3xx_ecc_cc_pub_to_psa_publ(CCEcpkiUserPublKey_t *pUserPublKey,
                                          uint8_t *psa_pub_key_buffer,
                                          size_t psa_pub_key_len);

psa_status_t cc3xx_ecc_psa_priv_to_cc_priv(psa_key_type_t key_type,
                                           psa_key_bits_t key_bits,
                                           const uint8_t *key_buffer,
                                           size_t key_buffer_size,
                                           CCEcpkiUserPrivKey_t *pUserPrivKey);
#endif /* CC3XX_PSA_DRIVER_ECC_UTIL_H */