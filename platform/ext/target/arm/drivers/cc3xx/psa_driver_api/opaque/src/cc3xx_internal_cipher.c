/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** \file cc3xx_internal_cipher.c
 *
 * This file contains the implementation of internal functions
 * required by the PSA driver modules to request functionalities
 * from the low level driver ciphers that are common to multiple
 * PSA API modules, i.e. they can be shared.
 */

/* ToDo: This needs to be sorted out at TF-M level
 * To be able to include the PSA style configuration
 */
#include "mbedtls/build_info.h"

#include <string.h>
#include "psa/crypto.h"
#include "cc3xx_crypto_primitives_private.h"
#include "cc3xx_stdlib.h"
#include "cc3xx_misc.h"
#include "cc3xx_internal_cipher.h"
#include "cc3xx_aes.h"
#ifndef CC3XX_PSA_API_CONFIG_FILE
#include "cc3xx_psa_api_config.h"
#else
#include CC3XX_PSA_API_CONFIG_FILE
#endif
#include "cc3xx_rng.h"

#if defined(PSA_WANT_KEY_TYPE_AES)
/**
 * @brief Setup AES internally. This can be called either from Cipher or AEAD
 *        modules
 *
 * @param[out] state           Low level driver state object for AES
 * @param[in]  attributes      Key attributes structure
 * @param[in]  key_id          The ID of the key, used for encryption or decryption
 * @param[in]  alg             Algorithm to be used with AES
 * @param[in]  dir             Encrypt or decrypt direction
 * @return psa_status_t
 */
static psa_status_t cc3xx_internal_aes_setup(
    struct cc3xx_aes_state_t *state,
    const psa_key_attributes_t *attributes,
    const uint32_t key_id,
    psa_algorithm_t alg,
    psa_encrypt_or_decrypt_t dir)
{
    psa_algorithm_t default_alg = PSA_ALG_AEAD_WITH_DEFAULT_LENGTH_TAG(alg);
    cc3xx_aes_mode_t mode;

    switch (alg) {
#if defined(PSA_WANT_ALG_CBC_NO_PADDING)
    case PSA_ALG_CBC_NO_PADDING:
        mode = CC3XX_AES_MODE_CBC;
        break;
#endif
#if defined(PSA_WANT_ALG_CBC_PKCS7)
    case PSA_ALG_CBC_PKCS7:
        mode = CC3XX_AES_MODE_CBC;
        break;
#endif
#if defined(PSA_WANT_ALG_ECB_NO_PADDING)
    case PSA_ALG_ECB_NO_PADDING:
        mode = CC3XX_AES_MODE_ECB;
        break;
#endif
#if defined(PSA_WANT_ALG_CTR)
    case PSA_ALG_CTR:
        mode = CC3XX_AES_MODE_CTR;
        break;
#endif
    default:
        /* Check if this is an AEAD mode if it does not match any Cipher */
        switch (default_alg) {
#if defined(PSA_WANT_ALG_GCM)
        case PSA_ALG_GCM:
            mode = CC3XX_AES_MODE_GCM;
            break;
#endif
#if defined(PSA_WANT_ALG_CCM)
        case PSA_ALG_CCM:
            mode = CC3XX_AES_MODE_CCM;
            break;
#endif
        default:
            return PSA_ERROR_INVALID_ARGUMENT;
        }
    }

    /* Just use the state object as a cache */
    state->mode = mode;
    state->direction = (dir == PSA_CRYPTO_DRIVER_ENCRYPT) ?
                CC3XX_AES_DIRECTION_ENCRYPT : CC3XX_AES_DIRECTION_DECRYPT;

    return PSA_SUCCESS;
}
#endif /* PSA_WANT_KEY_TYPE_AES */

/** \defgroup psa_internal_cipher Internal modules requires from PSA to work with AES
 *
 *  Functions required by PSA driver API modules to request AES functionalities
 *  from the low level driver
 *
 *  @{
 */
psa_status_t cc3xx_internal_cipher_setup_init(
        cc3xx_cipher_operation_t *operation,
        const psa_key_attributes_t *attributes,
        const uint32_t key_id,
        psa_algorithm_t alg,
        psa_encrypt_or_decrypt_t dir)
{
    psa_key_type_t key_type = PSA_KEY_TYPE_NONE;
    size_t key_bits = 0;

    CC3XX_ASSERT(operation != NULL);
    CC3XX_ASSERT(attributes != NULL);

    key_type = psa_get_key_type(attributes);
    key_bits = psa_get_key_bits(attributes);

    operation->key_type = key_type;
    operation->alg = alg;
    operation->key_bits = key_bits;
    operation->last_output_num_bytes = 0; /* Keeps track of bytes produced in output */
    operation->cipher_is_initialized = false; /* It will not initialize any low level module here */
    operation->iv_length = 0; /* Generic IV length passed from the PSA API layer */
    operation->aes.key_id = key_id;

#if defined(PSA_WANT_ALG_CBC_PKCS7)
    if (alg == PSA_ALG_CBC_PKCS7) {
        memset(operation->pkcs7_last_block, 0, sizeof(operation->pkcs7_last_block));
        operation->pkcs7_last_block_size = 0;
    }
#endif /* PSA_WANT_ALG_CBC_PKCS7 */

    switch (operation->key_type) {
#if defined(PSA_WANT_KEY_TYPE_AES)
    case PSA_KEY_TYPE_AES:
        return cc3xx_internal_aes_setup(&(operation->aes),
                            attributes, key_id, alg, dir);
#endif /* PSA_WANT_KEY_TYPE_AES */

    default:
        return PSA_ERROR_NOT_SUPPORTED;
    }

    return PSA_ERROR_CORRUPTION_DETECTED;
}

psa_status_t cc3xx_internal_cipher_setup_set_iv(
        cc3xx_cipher_operation_t *operation,
        const uint8_t *iv, size_t iv_length)
{
    CC3XX_ASSERT(operation != NULL);
    CC3XX_ASSERT(!iv_length ^ (iv != NULL));

    switch (operation->key_type) {
#if defined(PSA_WANT_KEY_TYPE_AES)
    case PSA_KEY_TYPE_AES:

        cc3xx_dpa_hardened_word_copy(operation->aes.iv, (uint32_t *)iv,
                                     iv_length / sizeof(uint32_t));
        /* Copy unaligned bytes */
        if (iv_length % sizeof(uint32_t)) {
            size_t words_copied = iv_length / sizeof(uint32_t);
            memcpy(&operation->aes.iv[words_copied],
                   &iv[words_copied * sizeof(uint32_t)],
                   iv_length % sizeof(uint32_t));
        }

        operation->iv_length = iv_length;
        return PSA_SUCCESS;
#endif /* PSA_WANT_KEY_TYPE_AES */

    default:
        return PSA_ERROR_NOT_SUPPORTED;
    }

    return PSA_ERROR_CORRUPTION_DETECTED;
}

psa_status_t cc3xx_internal_cipher_setup_complete(
        cc3xx_cipher_operation_t *operation)
{
    cc3xx_err_t err;

    CC3XX_ASSERT(operation != NULL);

    if (operation->cipher_is_initialized == false) {

        /* Make sure the HW is configured on the low level context now */
        switch (operation->key_type) {
#if defined(PSA_WANT_KEY_TYPE_AES)
        case PSA_KEY_TYPE_AES:
            err = cc3xx_lowlevel_aes_init(operation->aes.direction,
                                          operation->aes.mode, operation->aes.key_id,
                                          NULL, 0,
                                          operation->aes.iv, operation->iv_length);
            if (err != CC3XX_ERR_SUCCESS) {
                return cc3xx_to_psa_err(err);
            }

            cc3xx_lowlevel_aes_set_tag_len(PSA_AEAD_TAG_LENGTH(operation->key_type, operation->key_bits, operation->alg));

#if defined(PSA_WANT_ALG_CCM)
            /* The fields below, i.e. aes_to_crypt_len and aes_to_auth_len are defined only
             * if CCM is enabled in the low level driver. Enabling the low level driver for
             * CCM is then a pre-requisite for having PSA_WANT_ALG_CCM in the PSA config
             */
            if (operation->aes.mode == CC3XX_AES_MODE_CCM) {
                cc3xx_lowlevel_aes_set_data_len(operation->aes.aes_to_crypt_len, operation->aes.aes_to_auth_len);
            }
#endif /* PSA_WANT_ALG_CCM */
            break;
#endif /* PSA_WANT_KEY_TYPE_AES */
        default:
            (void)err;
            return PSA_ERROR_NOT_SUPPORTED;
        }

        operation->cipher_is_initialized = true;
        return PSA_SUCCESS;

    } else {

        /* Just set the state in case initialization has happened */
        switch (operation->key_type) {
#if defined(PSA_WANT_KEY_TYPE_AES)
        case PSA_KEY_TYPE_AES:
            cc3xx_lowlevel_aes_set_state(&(operation->aes));
            break;
#endif /* PSA_WANT_KEY_TYPE_AES */
        default:
            return PSA_ERROR_NOT_SUPPORTED;
        }

        return PSA_SUCCESS;
    } /* operation->cipher_is_initialized */
}

/** @} */ // end of psa_internal_cipher
