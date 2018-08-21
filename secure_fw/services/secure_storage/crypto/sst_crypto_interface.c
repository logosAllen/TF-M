/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "sst_crypto_interface.h"
#include "secure_fw/services/secure_storage/sst_utils.h"

/* pre include mbedTLS headers */
#define LIB_PREFIX_NAME __tfm_storage__
#include "mbedtls_global_symbols.h"

#define MBEDTLS_CONFIG_FILE "tfm_mbedtls_config.h"
#include "mbedtls/gcm.h"
#include "mbedtls/pkcs5.h"
#include "mbedtls/memory_buffer_alloc.h"
#include "platform/include/tfm_plat_crypto_keys.h"

#ifdef SST_KEY_DERIVATION
#include "secure_fw/services/secure_storage/nonce/sst_nonce.h"
#endif

/* FIXME: most of this implementation will be replaced by crypto service API
 *        calls
 */

#define SST_MBEDTLS_MEM_BUF_LEN 512

static mbedtls_gcm_context sst_crypto_gcm_ctx = { { 0 } };
static uint8_t sst_crypto_iv_buf[SST_IV_LEN_BYTES];

/* Static buffer to be used by mbedtls for memory allocation */
static uint8_t mbedtls_mem_buf[SST_MBEDTLS_MEM_BUF_LEN];

#define SST_CRYPTO_MAX_KEY_LEN  (0x7FFFFFFF)

#ifdef SST_KEY_DERIVATION

#define SST_CRYPTO_HUK_SIZE          SST_KEY_LEN_BYTES
#define SST_CRYPTO_SRK_SIZE          SST_KEY_LEN_BYTES
#define SST_CRYPTO_SST_KEY_SIZE      SST_KEY_LEN_BYTES
#define SST_CRYPTO_INVALID_DATA_VAL  0
#define SST_CRYPTO_SST_KEY_INVALID   0
#define SST_CRYPTO_SST_KEY_VALID     1
#define SST_CRYPTO_SHA256_SIZE       32
#define SST_CRYPTO_USE_HMAC          1
#define SST_CRYPTO_MAX_TOKEN_SIZE    16

struct sst_file_nonce_t {
    uint32_t fid;                              /*!< File ID */
    int32_t  owner_id;                         /*!< ID of file owner */
    uint8_t  token[SST_CRYPTO_MAX_TOKEN_SIZE]; /*!< Token value */
};

struct __attribute__((__packed__)) sst_key_t {
    uint8_t val[SST_CRYPTO_SST_KEY_SIZE]; /*!< SST key value */
    uint8_t state;       /*!< SST key state */
    uint8_t reserved[3]; /*!< 32 bits alignment */
};

struct sst_crypto_key_ctx_t {
    struct sst_file_nonce_t file_nonce;  /*!< File nonce value */
    struct sst_key_t sst_key;            /*!< SST service SST key to derive
                                          *   the object keys
                                          */
};

/* SST crypto key context */
static struct sst_crypto_key_ctx_t sst_key_ctx;

#define SST_CRYPTO_FILE_NONCE_SIZE  sizeof(struct sst_file_nonce_t)
#define SST_CRYPTO_KEY_CTX_SIZE     sizeof(struct sst_crypto_key_ctx_t)

/**
 * \brief Key derivation function (KDF)
 *
 * \param[in]  key        Pointer to the key used to derive the new key
 * \param[in]  k_len      Key length
 * \param[in]  nonce      Nonce value
 * \param[in]  n_len      Nonce length
 * \param[in]  d_key_len  Derived key length
 * \param[out] d_key      Buffer pointer to store the derived key
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
static enum psa_sst_err_t sst_crypto_kdf(const uint8_t *key, uint32_t k_len,
                                         const uint8_t *nonce, uint32_t n_len,
                                         uint32_t d_key_len, uint8_t *d_key)
{
    const mbedtls_md_info_t *info_sha256;
    uint32_t itr_cnt = SST_CRYPTO_SHA256_SIZE;
    int32_t ret;
    mbedtls_md_context_t sha256_ctx;

    mbedtls_md_init(&sha256_ctx);

    info_sha256 = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (info_sha256 == NULL) {
        mbedtls_md_free(&sha256_ctx);
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    ret = mbedtls_md_setup(&sha256_ctx, info_sha256, SST_CRYPTO_USE_HMAC);
    if (ret != 0) {
        mbedtls_md_free(&sha256_ctx);
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    if (d_key_len > SST_CRYPTO_SHA256_SIZE) {
        itr_cnt = d_key_len;
    }

    ret = mbedtls_pkcs5_pbkdf2_hmac(&sha256_ctx, key, k_len, nonce, n_len,
                                    itr_cnt, d_key_len, d_key);

    mbedtls_md_free(&sha256_ctx);

    if (ret != 0) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    return PSA_SST_ERR_SUCCESS;
}

/**
 * \brief Derives a new key based on the given key and a random nonce
 *        value.
 *
 * \note  The nonce value is generated and stored inside the function based on
 *        the provided nonce type.
 *
 * \param[in]  key        Pointer to the key used to derive the new key
 * \param[in]  k_len      Key length
 * \param[in]  n_type     Nonce type to use
 * \param[in]  d_key_len  Derived key length
 * \param[out] d_key      Buffer pointer to store the derived key
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
static enum psa_sst_err_t sst_crypto_derive_key(const uint8_t *key,
                                                uint32_t k_len,
                                                enum sst_nonce_t n_type,
                                                uint32_t d_key_len,
                                                uint8_t *d_key)
{
    enum psa_sst_err_t err;
    uint8_t nonce[SST_NONCE_SIZE];
    int32_t nonce_valid;

    err = sst_nonce_read(n_type, SST_NONCE_SIZE, nonce);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    /* Validate nonce value to know if the a current stored nonce value is
     * valid.
     */
    nonce_valid = sst_nonce_validate(nonce, SST_NONCE_SIZE);
    if (nonce_valid == SST_NONCE_INVALID) {
        /* Generate a nonce value */
        err = sst_nonce_generate(SST_NONCE_SIZE, nonce);
        if (err != PSA_SST_ERR_SUCCESS) {
            return err;
        }
    }

    /* Derive key */
    err = sst_crypto_kdf(key, k_len, nonce, SST_NONCE_SIZE, d_key_len, d_key);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    if (nonce_valid == SST_NONCE_INVALID) {
       /* Save new nonce value */
       err = sst_nonce_write(n_type, SST_NONCE_SIZE, nonce);
    }


    return err;
}

/**
 * \brief Gets storage root key (SRK) which is derived from HUK and a random
 *        nonce value.
 *
 * \param[in]  k_len  Key length
 * \param[out] key    Buffer pointer to store the SRK key
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
static enum psa_sst_err_t sst_crypto_get_srk(uint32_t k_len, uint8_t *key)
{
    uint8_t huk[SST_CRYPTO_HUK_SIZE];
    enum tfm_plat_err_t plat_err;

    /* FIXME: The SST service has to get storage root key (SRK) from the crypto
     *        service directly as the HUK must not be accessible to SST
     *        service.
     *        For the moment, the following implementation generates the SRK.
     */
    plat_err = tfm_plat_get_crypto_huk(huk, SST_CRYPTO_HUK_SIZE);
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    /* Derive SRK from HUK and SRK nonce value */
    return sst_crypto_derive_key(huk, SST_CRYPTO_HUK_SIZE,
                                 SST_SRK_NONCE, k_len, key);
}
#endif /* SST_KEY_DERIVATION */

enum psa_sst_err_t sst_crypto_init(void)
{
    mbedtls_gcm_free(&sst_crypto_gcm_ctx);

    /* Initialise the mbedtls static memory allocator so that mbedtls allocates
     * memory from the provided static buffer instead of from the heap.
     */
    mbedtls_memory_buffer_alloc_init(mbedtls_mem_buf, SST_MBEDTLS_MEM_BUF_LEN);

    mbedtls_gcm_init(&sst_crypto_gcm_ctx);

#ifdef SST_KEY_DERIVATION
    /* Initialise context structure */
    sst_utils_memset(&sst_key_ctx, SST_CRYPTO_INVALID_DATA_VAL,
                     SST_CRYPTO_KEY_CTX_SIZE);
#endif

    /* Currently returns SUCCESS as the mbedtls functions called
     * are void. When integrated with crypto engine or service
     * a return value may be required.
     */
    return PSA_SST_ERR_SUCCESS;
}

#ifdef SST_KEY_DERIVATION
enum psa_sst_err_t sst_crypto_generate_sst_key(void)
{
    enum psa_sst_err_t err;
    uint8_t srk[SST_CRYPTO_SRK_SIZE];

    /* Get storage root key (SRK) */
    err = sst_crypto_get_srk(SST_CRYPTO_SRK_SIZE, srk);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    /* Derive SST key from SRK and SST nonce value */
    err = sst_crypto_derive_key(srk, SST_CRYPTO_SRK_SIZE, SST_KEY_NONCE,
                                SST_CRYPTO_SST_KEY_SIZE,
                                sst_key_ctx.sst_key.val);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    sst_key_ctx.sst_key.state = SST_CRYPTO_SST_KEY_VALID;

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_crypto_get_sst_key(uint32_t key_size, uint8_t *key)
{
    if (key_size < SST_CRYPTO_SST_KEY_SIZE) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    if (sst_key_ctx.sst_key.state == SST_CRYPTO_SST_KEY_INVALID) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    sst_utils_memcpy(key, sst_key_ctx.sst_key.val, SST_CRYPTO_SST_KEY_SIZE);

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_crypto_invalidate_sst_key(void)
{
    enum psa_sst_err_t err = PSA_SST_ERR_SUCCESS;

    if (sst_key_ctx.sst_key.state == SST_CRYPTO_SST_KEY_VALID) {
        sst_key_ctx.sst_key.state = SST_CRYPTO_SST_KEY_INVALID;
        sst_utils_memset(sst_key_ctx.sst_key.val, SST_DEFAULT_EMPTY_BUFF_VAL,
                         SST_CRYPTO_SST_KEY_SIZE);

        err = sst_nonce_invalidate(SST_KEY_NONCE);
    }

    return err;
}

enum psa_sst_err_t sst_crypto_get_file_key(uint32_t fid,
                                           int32_t owner_id,
                                           const uint8_t *token,
                                           uint32_t token_size,
                                           uint32_t key_size,
                                           uint8_t *key)
{
    enum psa_sst_err_t err;

    if (key_size < SST_KEY_LEN_BYTES) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    if (token_size > SST_CRYPTO_MAX_TOKEN_SIZE) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    /* Concatenate values to create nonce value for object key derivation */
    sst_key_ctx.file_nonce.fid = fid;
    sst_key_ctx.file_nonce.owner_id = owner_id;
    if (token_size > 0) {
        sst_utils_memcpy(sst_key_ctx.file_nonce.token, token, token_size);
    }

    /* Generate object key */
    err = sst_crypto_kdf(sst_key_ctx.sst_key.val, SST_CRYPTO_SST_KEY_SIZE,
                         (const uint8_t *)&sst_key_ctx.file_nonce,
                         SST_CRYPTO_FILE_NONCE_SIZE,
                         SST_CRYPTO_SST_KEY_SIZE, key);

    if (token_size > 0) {
        /* Clean nonce value used to generate the object key */
        sst_utils_memset(&sst_key_ctx.file_nonce, SST_CRYPTO_INVALID_DATA_VAL,
                         SST_CRYPTO_FILE_NONCE_SIZE);
    }

    return err;
}
#else
enum psa_sst_err_t sst_crypto_getkey(uint32_t key_len, uint8_t *key)
{
    enum tfm_plat_err_t err;

    /* FIXME: if key diversification is desired, the client ID
     * can be used to derive a key from the HUK derived key.
     * However, this is tricky for shared resources which can
     * be accessed by multiple clients (i.e. multiple client ID)
     *
     * To be fixed in later revisions. Currently, just use the
     * same HUK (derived) key for all the crypto operations.
     */
    err = tfm_plat_get_crypto_huk(key, key_len);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    return PSA_SST_ERR_SUCCESS;
}
#endif /* SST_KEY_DERIVATION*/

enum psa_sst_err_t sst_crypto_setkey(uint32_t key_len, const uint8_t *key)
{
    int32_t err;
    uint32_t keybits;

    if (key_len > SST_CRYPTO_MAX_KEY_LEN) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    keybits = (key_len * 8);

    err = mbedtls_gcm_setkey(&sst_crypto_gcm_ctx, MBEDTLS_CIPHER_ID_AES,
                             key, keybits);
    if (err != 0) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    return PSA_SST_ERR_SUCCESS;
}

void sst_crypto_set_iv(const union sst_crypto_t *crypto)
{
    sst_utils_memcpy(sst_crypto_iv_buf, crypto->ref.iv, SST_IV_LEN_BYTES);
}

void sst_crypto_get_iv(union sst_crypto_t *crypto)
{
    /* IV characteristic is algorithm dependent.
     * For GCM it is essential that it doesn't get repeated.
     * A simple increment will suffice.
     * FIXME:
     * Since IV is predictable in this case,
     * If there is no rollback protection, an attacker could
     * try to rollback the storage and encrypt another plaintext
     * block with same IV/Key pair; this breaks GCM usage rules.
     * One potential fix would be to generate IV through RNG
     */

    /* Logic:
     * IV is a 12 byte value. Read the old value and increment it by 1.
     * since there is no standard C support for 12 byte integer mathematics,
     * the increment need to performed manually. Increment the lower 8byte
     * as uint64_t value and then if the new value is 0, increment the upper
     * 4 bytes as uint32_t
     * Endian order doesn't really matter as objective is not to perform
     * machine accurate increment operation but to generate a non-repetitive
     * iv value.
     */

    uint64_t iv_l;
    uint32_t iv_h;

    sst_utils_memcpy(&iv_l, sst_crypto_iv_buf, sizeof(iv_l));
    sst_utils_memcpy(&iv_h, (sst_crypto_iv_buf+sizeof(iv_l)), sizeof(iv_h));
    iv_l++;
    /* If overflow, increment the MSBs */
    if (iv_l == 0) {
        iv_h++;
    }

    /* Update the local buffer */
    sst_utils_memcpy(sst_crypto_iv_buf, &iv_l, sizeof(iv_l));
    sst_utils_memcpy((sst_crypto_iv_buf + sizeof(iv_l)), &iv_h, sizeof(iv_h));
    /* Update the caller buffer */
    sst_utils_memcpy(crypto->ref.iv, sst_crypto_iv_buf, SST_IV_LEN_BYTES);
}

enum psa_sst_err_t sst_crypto_encrypt_and_tag(
                                           union sst_crypto_t *crypto,
                                           const uint8_t *add, uint32_t add_len,
                                           const uint8_t *in, uint32_t len,
                                           uint8_t *out)
{
    int32_t err;

    err = mbedtls_gcm_crypt_and_tag(&sst_crypto_gcm_ctx, MBEDTLS_GCM_ENCRYPT,
                                    len, crypto->ref.iv, SST_IV_LEN_BYTES, add,
                                    add_len, in, out, SST_TAG_LEN_BYTES,
                                    crypto->ref.tag);
    if (err != 0) {
        return PSA_SST_ERR_SYSTEM_ERROR;
    }

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_crypto_auth_and_decrypt(
                                           const union sst_crypto_t *crypto,
                                           const uint8_t *add, uint32_t add_len,
                                           const uint8_t *in, uint32_t len,
                                           uint8_t *out)
{
    int32_t err;

    err = mbedtls_gcm_auth_decrypt(&sst_crypto_gcm_ctx, len, crypto->ref.iv,
                                   SST_IV_LEN_BYTES, add, add_len,
                                   crypto->ref.tag, SST_TAG_LEN_BYTES,
                                   in, out);
    if (err != 0) {
        return PSA_SST_ERR_ASSET_NOT_FOUND;
    }

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_crypto_generate_auth_tag(union sst_crypto_t *crypto,
                                                const uint8_t *add,
                                                uint32_t add_len)
{
    enum psa_sst_err_t ret;

    ret = sst_crypto_encrypt_and_tag(crypto, add, add_len, 0, 0, 0);
    return ret;
}

enum psa_sst_err_t sst_crypto_authenticate(
                                         const union sst_crypto_t *crypto,
                                         const uint8_t *add, uint32_t add_len)
{
    uint32_t ret;

    ret = sst_crypto_auth_and_decrypt(crypto, add, add_len, 0, 0, 0);
    return ret;
}
