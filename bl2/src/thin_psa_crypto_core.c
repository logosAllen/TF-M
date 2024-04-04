/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
/**
 * \note This source file is derivative work of psa_crypto.c from the Mbed TLS project
*/
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#include "common.h"
#include "psa/crypto.h"
#include "psa_crypto_driver_wrappers.h"
#include "psa_crypto_driver_wrappers_no_static.h"
#include "tfm_plat_crypto_keys.h"
#include "tfm_plat_otp.h"

/* For mbedtls_psa_ecdsa_verify_hash() */
#include "psa_crypto_ecp.h"

/* A few Mbed TLS definitions */
#include "mbedtls/entropy.h"
#include "mbedtls/ecp.h"

#if !defined(MCUBOOT_BUILTIN_KEY)
#   define MCUBOOT_THIN_PSA_CRYPTO_CORE_KEY_ID  (0x1)
#else /* !MCUBOOT_BUILTIN_KEY */
#   define MCUBOOT_BUILTIN_KEY_ID_MIN   (0x1)
#   define MCUBOOT_BUILTIN_KEY_ID_MAX   (MCUBOOT_IMAGE_NUMBER)
#if defined(MCUBOOT_SIGN_EC256)
#   define PUBKEY_DATA_SIZE             (65)
#   define PUBKEY_BUF_SIZE              (68) /* Must be aligned to 4 Bytes */
#elif defined(MCUBOOT_SIGN_EC384)
#   define PUBKEY_DATA_SIZE             (97)
#   define PUBKEY_BUF_SIZE              (100) /* Must be aligned to 4 Bytes */
#endif /* MCUBOOT_SIGN_EC256 */
#endif /* !MCUBOOT_BUILTIN_KEY */

/**
 *  \note MCUboot uses the keys by importing them after parsing and then using
 *        them right away in the following call, so it makes sense to avoid a copy
 *        of data and just directly use the pointer to key material from the
 *        caller. The psa_import_key() call does not cross any security boundary.
 */
struct thin_key_slot_s {
    const uint8_t *buf;
    size_t len;
    psa_key_attributes_t attr;
};

#if !defined(MCUBOOT_BUILTIN_KEY)
static struct thin_key_slot_s g_key_slot = {0};
#else
static uint8_t pubkey_data[PUBKEY_BUF_SIZE];
static struct thin_key_slot_s g_key_slot = {
    .buf  = pubkey_data,
    .len  = sizeof(pubkey_data),
    .attr = {0},
};
#endif /* !MCUBOOT_BUILTIN_KEY */

static mbedtls_psa_external_random_context_t *g_ctx = NULL;

psa_status_t psa_crypto_init(void)
{
    psa_status_t status = psa_driver_wrapper_init();

    /* This will have to perform RNG/DRBG init in case that will be ever required by
     * any API
     */
    return status;
}

psa_status_t psa_hash_abort(psa_hash_operation_t *operation)
{
    /* Aborting a non-active operation is allowed */
    if (operation->id == 0) {
        return PSA_SUCCESS;
    }

    psa_status_t status = psa_driver_wrapper_hash_abort(operation);
    operation->id = 0;

    return status;
}

psa_status_t psa_hash_setup(psa_hash_operation_t *operation,
                            psa_algorithm_t alg)
{
    psa_status_t status;

    /* A context must be freshly initialized before it can be set up. */
    assert(operation->id == 0);
    assert(PSA_ALG_IS_HASH(alg));

    /* Ensure all of the context is zeroized, since PSA_HASH_OPERATION_INIT only
     * directly zeroes the int-sized dummy member of the context union. */
    memset(&operation->ctx, 0, sizeof(operation->ctx));

    status = psa_driver_wrapper_hash_setup(operation, alg);

    if (status != PSA_SUCCESS) {
        psa_hash_abort(operation);
    }

    return status;
}

psa_status_t psa_hash_update(psa_hash_operation_t *operation,
                             const uint8_t *input,
                             size_t input_length)
{
    psa_status_t status;

    assert(operation->id != 0);

    /* Don't require hash implementations to behave correctly on a
     * zero-length input, which may have an invalid pointer. */
    if (input_length == 0) {
        return PSA_SUCCESS;
    }

    status = psa_driver_wrapper_hash_update(operation, input, input_length);

    if (status != PSA_SUCCESS) {
        psa_hash_abort(operation);
    }

    return status;
}

psa_status_t psa_hash_finish(psa_hash_operation_t *operation,
                             uint8_t *hash,
                             size_t hash_size,
                             size_t *hash_length)
{
    *hash_length = 0;
    assert(operation->id != 0);

    psa_status_t status = psa_driver_wrapper_hash_finish(
        operation, hash, hash_size, hash_length);
    psa_hash_abort(operation);
    return status;
}

#if !defined(MCUBOOT_BUILTIN_KEY)
/* The key management subsystem is simplified to support only the BL2 required
 * use case
 */
psa_status_t psa_import_key(const psa_key_attributes_t *attributes,
                            const uint8_t *data,
                            size_t data_length,
                            psa_key_id_t *key)
{
#if defined(MCUBOOT_SIGN_RSA)
    /* This is either a 2048, 3072 or 4096 bit RSA key, hence the TLV must place
     * the length at index (6,7) with a leading 0x00. The leading 0x00 is due to
     * to the fact that the MSB will always be set for RSA keys where the length
     * is a multiple of 8 bits
     */
    const size_t bits =
        PSA_BYTES_TO_BITS((((uint16_t)data[6]) << 8) | (uint16_t)data[7]) - 8;

    /* Loading RSA keys through Mbed TLS APIs would involve a call to the following
     * function that parses the ASN.1 structure as input. MCUboot though uses the
     * same format that is expected by the driver wrappers, hence we can just copy
     * the input data in the key_slot buffer, and update the size in bits of the
     * key by looking at the proper field of the encoding
     *
     *      psa_status_t status = mbedtls_psa_rsa_import_key(
     *                                    attributes, data, data_length,
     *                                    g_key_slot.buf, sizeof(g_key_slot.buf),
     *                                    &g_key_slot.len, &bits);
     *
     *      if (status != PSA_SUCCESS) {
     *          return status;
     *      }
     */
#elif defined(MCUBOOT_SIGN_EC256) || defined(MCUBOOT_SIGN_EC384)
    /* The public key is supported in uncompressed format, i.e. 0x04 X Y, for 256
     * or 384 bit lengths
     */
    const size_t bits = PSA_BYTES_TO_BITS((data_length - 1)/2);

    /* The format expected by the driver wrappers for signature verification is
     * the uncompressed format, i.e. 0x04 X Y, hence we can just copy it directly
     * similarly to what has been done for the RSA case. The bits field is computed
     * by evaluating the the size of X (or Y)
     *
     *      psa_status_t status = mbedtls_psa_ecp_import_key(
     *                                    attributes, data, data_length,
     *                                    g_key_slot.buf, sizeof(g_key_slot.buf),
     *                                    &g_key_slot.len, &bits);
     *
     *      if (status != PSA_SUCCESS) {
     *          return status;
     *      }
     */
#endif

    g_key_slot.buf = data;
    g_key_slot.len = data_length;

    memcpy(&g_key_slot.attr, attributes, sizeof(psa_key_attributes_t));
    g_key_slot.attr.bits = (psa_key_bits_t)bits;
    *key = MCUBOOT_THIN_PSA_CRYPTO_CORE_KEY_ID;

    return PSA_SUCCESS;
}

psa_status_t psa_get_key_attributes(psa_key_id_t key,
                                    psa_key_attributes_t *attributes)
{
    assert(g_key_slot.attr.bits != 0 &&
              key == MCUBOOT_THIN_PSA_CRYPTO_CORE_KEY_ID);
    memcpy(attributes, &g_key_slot.attr, sizeof(psa_key_attributes_t));
    return PSA_SUCCESS;
}
#endif /* !MCUBOOT_BUILTIN_KEY */

psa_status_t psa_destroy_key(psa_key_id_t key)
{
    (void)key;

    memset(&g_key_slot, 0, sizeof(struct thin_key_slot_s));
    return PSA_SUCCESS;
}

#ifdef MCUBOOT_BUILTIN_KEY
static psa_status_t get_builtin_public_key(psa_key_id_t key_id,
                                           psa_algorithm_t alg)
{
    enum tfm_plat_err_t plat_err;

    if (key_id < MCUBOOT_BUILTIN_KEY_ID_MIN ||
        key_id > MCUBOOT_BUILTIN_KEY_ID_MAX) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    /* Decrease key ID by MCUBOOT_BUILTIN_KEY_ID_MIN as zero (PSA_KEY_ID_NULL)
     * is reserved and considered invalid.
     */
    plat_err = tfm_plat_otp_read(
            (PLAT_OTP_ID_BL2_ROTPK_0 + (key_id - MCUBOOT_BUILTIN_KEY_ID_MIN)),
            PUBKEY_BUF_SIZE,
            g_key_slot.buf);
    if (plat_err == TFM_PLAT_ERR_SUCCESS) {
        g_key_slot.len = PUBKEY_DATA_SIZE;
    } else {
        memset(&g_key_slot, 0, sizeof(struct thin_key_slot_s));
        return PSA_ERROR_GENERIC_ERROR;
    }

    psa_set_key_usage_flags(&g_key_slot.attr, PSA_KEY_USAGE_VERIFY_HASH);
    psa_set_key_algorithm(&g_key_slot.attr, alg);
#if defined(MCUBOOT_SIGN_RSA)
    psa_set_key_type(&g_key_slot.attr, PSA_KEY_TYPE_RSA_PUBLIC_KEY);
#elif defined(MCUBOOT_SIGN_EC256) || defined(MCUBOOT_SIGN_EC384)
    psa_set_key_type(&g_key_slot.attr,
                     PSA_KEY_TYPE_ECC_PUBLIC_KEY(PSA_ECC_FAMILY_SECP_R1));
#endif
    psa_set_key_bits(&g_key_slot.attr,
                     PSA_BYTES_TO_BITS((g_key_slot.len - 1)/2));

    return PSA_SUCCESS;
}
#endif /* MCUBOOT_BUILTIN_KEY */

/* Signature verification supports only RSA or ECDSA with P256 or P384 */
psa_status_t psa_verify_hash(psa_key_id_t key,
                             psa_algorithm_t alg,
                             const uint8_t *hash,
                             size_t hash_length,
                             const uint8_t *signature,
                             size_t signature_length)
{
    psa_status_t status;

#if !defined(MCUBOOT_BUILTIN_KEY)
    assert(key == MCUBOOT_THIN_PSA_CRYPTO_CORE_KEY_ID);
#else
    assert(key != PSA_KEY_ID_NULL);

    if (get_builtin_public_key(key, alg) != PSA_SUCCESS) {
        return status;
    }
#endif /* !MCUBOOT_BUILTIN_KEY */

    status = psa_driver_wrapper_verify_hash(
                &g_key_slot.attr,
                g_key_slot.buf, g_key_slot.len,
                alg, hash, hash_length,
                signature, signature_length);

    return status;
}

psa_status_t mbedtls_to_psa_error(int ret)
{
    /* We don't require precise error translation */
    if (!ret) {
        return PSA_SUCCESS;
    } else {
        return PSA_ERROR_GENERIC_ERROR;
    }
}

#if defined(MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG)
int mbedtls_psa_get_random(void *p_rng,
                           unsigned char *output,
                           size_t output_size)
{
    /* This function takes a pointer to the RNG state because that's what
     * classic mbedtls functions using an RNG expect. The PSA RNG manages
     * its own state internally and doesn't let the caller access that state.
     * So we just ignore the state parameter, and in practice we'll pass
     * NULL. */
    (void) p_rng;
    psa_status_t status = psa_generate_random(output, output_size);
    if (status == PSA_SUCCESS) {
        return 0;
    } else {
        return MBEDTLS_ERR_ENTROPY_SOURCE_FAILED;
    }
}
#endif /* MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG */

psa_status_t psa_generate_random(uint8_t *output,
                                 size_t output_size)
{
#if defined(MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG)

    size_t output_length = 0;
    psa_status_t status = mbedtls_psa_external_get_random(g_ctx,
                                                          output, output_size,
                                                          &output_length);
    if (status != PSA_SUCCESS) {
        return status;
    }
    /* Breaking up a request into smaller chunks is currently not supported
     * for the external RNG interface. */
    if (output_length != output_size) {
        return PSA_ERROR_INSUFFICIENT_ENTROPY;
    }
    return PSA_SUCCESS;

#endif
    return PSA_ERROR_NOT_SUPPORTED;
}

/* This gets linked by the driver wrapper if no driver is present */
psa_status_t psa_verify_hash_builtin(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    psa_algorithm_t alg, const uint8_t *hash, size_t hash_length,
    const uint8_t *signature, size_t signature_length)
{
#if defined(MCUBOOT_SIGN_RSA)
    if (PSA_KEY_TYPE_IS_RSA(attributes->type)) {
        if (PSA_ALG_IS_RSA_PKCS1V15_SIGN(alg) ||
            PSA_ALG_IS_RSA_PSS(alg)) {
#if defined(MBEDTLS_PSA_BUILTIN_ALG_RSA_PSS)
            return mbedtls_psa_rsa_verify_hash(
                attributes,
                key_buffer, key_buffer_size,
                alg, hash, hash_length,
                signature, signature_length);
#endif /* defined(MBEDTLS_PSA_BUILTIN_ALG_RSA_PSS) */
        } else {
            return PSA_ERROR_INVALID_ARGUMENT;
        }
    }
#elif defined(MCUBOOT_SIGN_EC256) || defined(MCUBOOT_SIGN_EC384)
    if (PSA_KEY_TYPE_IS_ECC(psa_get_key_type(attributes))) {
        if (PSA_ALG_IS_ECDSA(alg)) {
#if defined(MBEDTLS_PSA_BUILTIN_ALG_ECDSA) || \
            defined(MBEDTLS_PSA_BUILTIN_ALG_DETERMINISTIC_ECDSA)
            return mbedtls_psa_ecdsa_verify_hash(
                attributes,
                key_buffer, key_buffer_size,
                alg, hash, hash_length,
                signature, signature_length);
#endif /* defined(MBEDTLS_PSA_BUILTIN_ALG_ECDSA) ||
        * defined(MBEDTLS_PSA_BUILTIN_ALG_DETERMINISTIC_ECDSA) */
        } else {
            return PSA_ERROR_INVALID_ARGUMENT;
        }
    }
#endif

    (void) key_buffer;
    (void) key_buffer_size;
    (void) hash;
    (void) hash_length;
    (void) signature;
    (void) signature_length;

    return PSA_ERROR_NOT_SUPPORTED;
}

/* Required when Mbed TLS backend converts from PSA to Mbed TLS native */
mbedtls_ecp_group_id mbedtls_ecc_group_of_psa(psa_ecc_family_t curve,
                                              size_t bits,
                                              int bits_is_sloppy)
{
    switch (curve) {
        case PSA_ECC_FAMILY_SECP_R1:
            switch (bits) {
#if defined(PSA_WANT_ECC_SECP_R1_192)
                case 192:
                    return MBEDTLS_ECP_DP_SECP192R1;
#endif
#if defined(PSA_WANT_ECC_SECP_R1_224)
                case 224:
                    return MBEDTLS_ECP_DP_SECP224R1;
#endif
#if defined(PSA_WANT_ECC_SECP_R1_256)
                case 256:
                    return MBEDTLS_ECP_DP_SECP256R1;
#endif
#if defined(PSA_WANT_ECC_SECP_R1_384)
                case 384:
                    return MBEDTLS_ECP_DP_SECP384R1;
#endif
#if defined(PSA_WANT_ECC_SECP_R1_521)
                case 521:
                    return MBEDTLS_ECP_DP_SECP521R1;
                case 528:
                    if (bits_is_sloppy) {
                        return MBEDTLS_ECP_DP_SECP521R1;
                    }
                    break;
#endif
            }
            break;

        case PSA_ECC_FAMILY_BRAINPOOL_P_R1:
            switch (bits) {
#if defined(PSA_WANT_ECC_BRAINPOOL_P_R1_256)
                case 256:
                    return MBEDTLS_ECP_DP_BP256R1;
#endif
#if defined(PSA_WANT_ECC_BRAINPOOL_P_R1_384)
                case 384:
                    return MBEDTLS_ECP_DP_BP384R1;
#endif
#if defined(PSA_WANT_ECC_BRAINPOOL_P_R1_512)
                case 512:
                    return MBEDTLS_ECP_DP_BP512R1;
#endif
            }
            break;

        case PSA_ECC_FAMILY_MONTGOMERY:
            switch (bits) {
#if defined(PSA_WANT_ECC_MONTGOMERY_255)
                case 255:
                    return MBEDTLS_ECP_DP_CURVE25519;
                case 256:
                    if (bits_is_sloppy) {
                        return MBEDTLS_ECP_DP_CURVE25519;
                    }
                    break;
#endif
#if defined(PSA_WANT_ECC_MONTGOMERY_448)
                case 448:
                    return MBEDTLS_ECP_DP_CURVE448;
#endif
            }
            break;

        case PSA_ECC_FAMILY_SECP_K1:
            switch (bits) {
#if defined(PSA_WANT_ECC_SECP_K1_192)
                case 192:
                    return MBEDTLS_ECP_DP_SECP192K1;
#endif
#if defined(PSA_WANT_ECC_SECP_K1_224)
                case 224:
                    return MBEDTLS_ECP_DP_SECP224K1;
#endif
#if defined(PSA_WANT_ECC_SECP_K1_256)
                case 256:
                    return MBEDTLS_ECP_DP_SECP256K1;
#endif
            }
            break;
    }

    (void) bits_is_sloppy;
    return MBEDTLS_ECP_DP_NONE;
}

/* We don't need the full driver wrapper, we know the key is already a public key */
psa_status_t psa_driver_wrapper_export_public_key(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    uint8_t *data, size_t data_size, size_t *data_length )
{
    (void)attributes;

    assert(key_buffer_size <= data_size);
    memcpy(data, key_buffer, key_buffer_size);
    *data_length = key_buffer_size;

    return PSA_SUCCESS;
}
