/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_psa_raw_key_agreement.h"

static psa_status_t cc3xx_key_agreement_ecdh(
        psa_ecc_family_t curve, psa_key_bits_t key_bits,
        const uint8_t *priv_key, size_t priv_key_size,
        const uint8_t *publ_key, size_t publ_key_size,
        uint8_t *output, size_t output_size)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    cc3xx_ecdh_context_t ctx;

    if (( ret = cc3xx_ecpki_get_domain_id(
            curve,
            key_bits,
            &ctx.domain_id) )
            != PSA_SUCCESS) {
        return ret;
    }

    if (( ret = cc3xx_ecpki_import_priv_key(
            ctx.domain_id,
            priv_key,
            priv_key_size,
            &ctx.priv_key) )
            != PSA_SUCCESS) {
        return ret;
    }

    if (( ret = cc3xx_ecpki_import_publ_key(
            ctx.domain_id,
            publ_key,
            publ_key_size,
            &ctx.publ_key) )
            != PSA_SUCCESS) {
        return ret;
    }

    if (( ret = cc3xx_ecdh_calc_secret(
            &ctx,
            output,
            &output_size) )
            != PSA_SUCCESS) {
        return ret;
    }

    return ret;
}

psa_status_t cc3xx_raw_key_agreement(
        const psa_key_attributes_t *attributes,
        const uint8_t *priv_key, size_t priv_key_size,
        const uint8_t *publ_key, size_t publ_key_size,
        uint8_t *output, size_t output_size, size_t *output_length,
        psa_algorithm_t alg)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_bits_t key_bits = psa_get_key_bits(attributes);
    psa_ecc_family_t curve = PSA_KEY_TYPE_ECC_GET_FAMILY(key_type);

    switch (alg) {
    case PSA_ALG_ECDH:
        if (( ret = cc3xx_key_agreement_ecdh(
                curve,
                key_bits,
                priv_key,
                priv_key_size,
                publ_key,
                publ_key_size,
                output,
                output_size) )
                != PSA_SUCCESS) {
            return ret;
        }

        *output_length = output_size;

        break;
    default:
        (void) priv_key;
        (void) priv_key_size;
        (void) publ_key;
        (void) publ_key_size;
        (void) output;
        (void) output_size;
        (void) output_length;

        return PSA_ERROR_NOT_SUPPORTED;
    }

    return ret;
}
