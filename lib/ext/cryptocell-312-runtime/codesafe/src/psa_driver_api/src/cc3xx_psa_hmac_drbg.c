/*
 *  HMAC_DRBG implementation (NIST SP 800-90)
 *
 *  Copyright The Mbed TLS Contributors
 *  SPDX-License-Identifier: Apache-2.0
 *
 *  Licensed under the Apache License, Version 2.0 (the "License"); you may
 *  not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 *  WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*
 *  The NIST SP 800-90A DRBGs are described in the following publication.
 *  http://csrc.nist.gov/publications/nistpubs/800-90A/SP800-90A.pdf
 *  References below are based on rev. 1 (January 2012).
 */

#include "cc3xx_psa_hmac_drbg.h"
#include "cc3xx_psa_hash.h"
#include "cc_pal_mem.h"
#include "psa/crypto.h"
#include <string.h>

#define SHA256_BYTES 32
#define SHA256_BLOCK_SIZE 64

static uint8_t hmac_ctx[128];

// NRF_CC3XX_PLATFORM_CHANGE - BEGIN
/* This function prepares to authenticate a new message
 * with the the same key as the previous operation. It is
 * the equivalent of mbedtls_md_hmac_reset but with direct calls
 * to sha256 functions instead of calling md_ function abstraction.
 */
static psa_status_t cc_hmac_sha256_reset(cc3xx_hash_operation_t *sha256_ctx)
{
    uint8_t *ipad;
    psa_status_t status;

    if (sha256_ctx == NULL)
        return (PSA_ERROR_INVALID_ARGUMENT);

    ipad = (uint8_t *)&hmac_ctx;

    status = cc3xx_hash_setup(sha256_ctx, PSA_ALG_SHA_256);
    if (status != PSA_SUCCESS) {
        return status;
    }

    return (cc3xx_hash_update(sha256_ctx, ipad, SHA256_BLOCK_SIZE));
}

/* This function finishes the HMAC operation, and writes
 * the result to the output buffer.It is the equivalent of
 * mbedtls_md_hmac_finish but with direct calls to sha256 functions instead of
 * calling md_ function abstraction.
 */
static psa_status_t cc_hmac_sha256_finish(cc3xx_hash_operation_t *sha256_ctx,
                                          unsigned char output[SHA256_BYTES])
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    unsigned char tmp[SHA256_BYTES];
    unsigned char *opad;
    size_t olen;

    if (sha256_ctx == NULL)
        return (PSA_ERROR_INVALID_ARGUMENT);

    opad = (unsigned char *)hmac_ctx + SHA256_BLOCK_SIZE;

    if ((ret = cc3xx_hash_finish(sha256_ctx, tmp, sizeof(tmp), &olen)) !=
        PSA_SUCCESS)
        return (ret);
    if ((ret = cc3xx_hash_setup(sha256_ctx, PSA_ALG_SHA_256)) != PSA_SUCCESS)
        return (ret);
    if ((ret = cc3xx_hash_update(sha256_ctx, opad, SHA256_BLOCK_SIZE)) !=
        PSA_SUCCESS)
        return (ret);
    if ((ret = cc3xx_hash_update(sha256_ctx, tmp, SHA256_BYTES)) != PSA_SUCCESS)
        return (ret);

    return (cc3xx_hash_finish(sha256_ctx, output, SHA256_BYTES, &olen));
}

static psa_status_t cc_hmac_sha256_starts(cc3xx_hash_operation_t *sha256_ctx,
                                          unsigned char *key, size_t keylen)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    unsigned char sum[SHA256_BLOCK_SIZE];
    unsigned char *ipad, *opad;
    size_t olen;
    size_t i;

    if (sha256_ctx == NULL)
        return (PSA_ERROR_INVALID_ARGUMENT);

    if (keylen > (size_t)SHA256_BLOCK_SIZE) {
        if ((ret = cc3xx_hash_setup(sha256_ctx, PSA_ALG_SHA_256)) !=
            PSA_SUCCESS) {
            goto cleanup;
        }

        if ((ret = cc3xx_hash_update(sha256_ctx, key, keylen)) != PSA_SUCCESS) {
            goto cleanup;
        }

        if ((ret = cc3xx_hash_finish(sha256_ctx, sum, SHA256_BLOCK_SIZE,
                                     &olen)) != PSA_SUCCESS) {
            goto cleanup;
        }

        keylen = SHA256_BYTES;
        key = sum;
    }

    ipad = (unsigned char *)&hmac_ctx;
    opad = (unsigned char *)&hmac_ctx + SHA256_BLOCK_SIZE;

    CC_PalMemSet(ipad, 0x36, SHA256_BLOCK_SIZE);
    CC_PalMemSet(opad, 0x5C, SHA256_BLOCK_SIZE);

    for (i = 0; i < keylen; i++) {
        ipad[i] = (unsigned char)(ipad[i] ^ key[i]);
        opad[i] = (unsigned char)(opad[i] ^ key[i]);
    }

    if ((ret = cc3xx_hash_setup(sha256_ctx, PSA_ALG_SHA_256)) != PSA_SUCCESS) {
        goto cleanup;
    }

    if ((ret = cc3xx_hash_update(sha256_ctx, ipad, SHA256_BLOCK_SIZE)) !=
        PSA_SUCCESS) {
        goto cleanup;
    }

cleanup:
    CC_PalMemSetZero(sum, sizeof(sum));

    return (ret);
}

/*
 * HMAC_DRBG context initialization
 */
void cc3xx_hmac_drbg_init(cc3xx_hmac_drbg_context *ctx)
{
    CC_PalMemSetZero(ctx, sizeof(cc3xx_hmac_drbg_context));

    ctx->reseed_interval = CC3XX_HMAC_DRBG_RESEED_INTERVAL;
}

/*
 * HMAC_DRBG update, using optional additional data (10.1.2.2)
 */
psa_status_t cc3xx_hmac_drbg_update_ret(cc3xx_hmac_drbg_context *ctx,
                                        const unsigned char *additional,
                                        size_t add_len)
{
    unsigned char rounds = (additional != NULL && add_len != 0) ? 2 : 1;
    unsigned char sep[1];
    unsigned char K[SHA256_BYTES];
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    for (sep[0] = 0; sep[0] < rounds; sep[0]++) {
        /* Step 1 or 4 */
        if ((ret = cc_hmac_sha256_reset(&ctx->sha256_ctx)) != PSA_SUCCESS)
            goto exit;
        if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, ctx->V, SHA256_BYTES)) !=
            PSA_SUCCESS)
            goto exit;
        if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, sep, 1)) != PSA_SUCCESS)
            goto exit;
        if (rounds == 2) {
            if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, additional,
                                         add_len)) != PSA_SUCCESS)
                goto exit;
        }
        if ((ret = cc_hmac_sha256_finish(&ctx->sha256_ctx, K)) != PSA_SUCCESS)
            goto exit;

        /* Step 2 or 5 */
        if ((ret = cc_hmac_sha256_starts(&ctx->sha256_ctx, K, SHA256_BYTES)) !=
            PSA_SUCCESS)
            goto exit;
        if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, ctx->V, SHA256_BYTES)) !=
            PSA_SUCCESS)
            goto exit;
        if ((ret = cc_hmac_sha256_finish(&ctx->sha256_ctx, ctx->V)) !=
            PSA_SUCCESS)
            goto exit;
    }

exit:
    CC_PalMemSetZero(K, sizeof(K));
    return (ret);
}

/*
 * Simplified HMAC_DRBG initialisation (for use with deterministic ECDSA)
 */
psa_status_t cc3xx_hmac_drbg_seed_buf(cc3xx_hmac_drbg_context *ctx,
                                      const unsigned char *data,
                                      size_t data_len)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    CC_PalMemSetZero(&ctx->sha256_ctx, sizeof(cc3xx_hash_operation_t));
    /*
     * Set initial working state.
     * Use the V memory location, which is currently all 0, to initialize the
     * MD context with an all-zero key. Then set V to its initial value.
     */
    if ((ret = cc_hmac_sha256_starts(&ctx->sha256_ctx, ctx->V, SHA256_BYTES)) !=
        PSA_SUCCESS)
        return (ret);
    CC_PalMemSet(ctx->V, 0x01, SHA256_BYTES);

    if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, data, data_len)) !=
        PSA_SUCCESS)
        return (ret);

    return (PSA_SUCCESS);
}

/*
 * Internal function used both for seeding and reseeding the DRBG.
 * Comments starting with arabic numbers refer to section 10.1.2.4
 * of SP800-90A, while roman numbers refer to section 9.2.
 */
static psa_status_t hmac_drbg_reseed_core(cc3xx_hmac_drbg_context *ctx,
                                          const unsigned char *additional,
                                          size_t len, int use_nonce)
{
    unsigned char seed[CC3XX_HMAC_DRBG_MAX_SEED_INPUT];
    size_t seedlen = 0;
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;

    {
        size_t total_entropy_len;

        if (use_nonce == 0)
            total_entropy_len = ctx->entropy_len;
        else
            total_entropy_len = ctx->entropy_len * 3 / 2;

        /* III. Check input length */
        if (len > CC3XX_HMAC_DRBG_MAX_INPUT ||
            total_entropy_len + len > CC3XX_HMAC_DRBG_MAX_SEED_INPUT) {
            return (PSA_ERROR_INVALID_ARGUMENT);
        }
    }

    CC_PalMemSetZero(seed, CC3XX_HMAC_DRBG_MAX_SEED_INPUT);

    /* IV. Gather entropy_len bytes of entropy for the seed */
    if ((ret = ctx->f_entropy(ctx->p_entropy, seed, ctx->entropy_len)) != 0) {
        return (PSA_ERROR_INSUFFICIENT_ENTROPY);
    }
    seedlen += ctx->entropy_len;

    /* For initial seeding, allow adding of nonce generated
     * from the entropy source. See Sect 8.6.7 in SP800-90A. */
    if (use_nonce) {
        /* Note: We don't merge the two calls to f_entropy() in order
         *       to avoid requesting too much entropy from f_entropy()
         *       at once. Specifically, if the underlying digest is not
         *       SHA-1, 3 / 2 * entropy_len is at least 36 Bytes, which
         *       is larger than the maximum of 32 Bytes that our own
         *       entropy source implementation can emit in a single
         *       call in configurations disabling SHA-512. */
        if ((ret = ctx->f_entropy(ctx->p_entropy, seed + seedlen,
                                  ctx->entropy_len / 2)) != 0) {
            return (PSA_ERROR_INSUFFICIENT_ENTROPY);
        }

        seedlen += ctx->entropy_len / 2;
    }

    /* 1. Concatenate entropy and additional data if any */
    if (additional != NULL && len != 0) {
        CC_PalMemCopy(seed + seedlen, additional, len);
        seedlen += len;
    }

    /* 2. Update state */
    if ((ret = cc3xx_hmac_drbg_update_ret(ctx, seed, seedlen)) != PSA_SUCCESS)
        goto exit;

    /* 3. Reset reseed_counter */
    ctx->reseed_counter = 1;

exit:
    /* 4. Done */
    CC_PalMemSetZero(seed, seedlen);
    return (ret);
}

/*
 * HMAC_DRBG reseeding: 10.1.2.4 + 9.2
 */
psa_status_t cc3xx_hmac_drbg_reseed(cc3xx_hmac_drbg_context *ctx,
                                    const unsigned char *additional, size_t len)
{
    return (hmac_drbg_reseed_core(ctx, additional, len, 0));
}

/*
 * HMAC_DRBG initialisation (10.1.2.3 + 9.1)
 *
 * The nonce is not passed as a separate parameter but extracted
 * from the entropy source as suggested in 8.6.7.
 */
psa_status_t
cc3xx_hmac_drbg_seed(cc3xx_hmac_drbg_context *ctx,
                     int (*f_entropy)(void *, unsigned char *, size_t),
                     void *p_entropy, const unsigned char *custom, size_t len)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    size_t md_size;

    CC_PalMemSetZero(&ctx->sha256_ctx, sizeof(cc3xx_hash_operation_t));

    md_size = SHA256_BYTES;

    /*
     * Set initial working state.
     * Use the V memory location, which is currently all 0, to initialize the
     * MD context with an all-zero key. Then set V to its initial value.
     */
    if ((ret = cc_hmac_sha256_starts(&ctx->sha256_ctx, ctx->V, md_size)) !=
        PSA_SUCCESS)
        return (ret);
    CC_PalMemSet(ctx->V, 0x01, md_size);

    ctx->f_entropy = f_entropy;
    ctx->p_entropy = p_entropy;

    if (ctx->entropy_len == 0) {
        /*
         * See SP800-57 5.6.1 (p. 65-66) for the security strength provided by
         * each hash function, then according to SP800-90A rev1 10.1 table 2,
         * min_entropy_len (in bits) is security_strength.
         *
         * (This also matches the sizes used in the NIST test vectors.)
         */
        ctx->entropy_len = md_size <= 20 ? 16 : /* 160-bits hash -> 128 bits */
                               md_size <= 28 ? 24
                                             : /* 224-bits hash -> 192 bits */
                                   32;         /* better (256+) -> 256 bits */
    }

    if ((ret = hmac_drbg_reseed_core(ctx, custom, len, 1 /* add nonce */)) !=
        PSA_SUCCESS) {
        return (ret);
    }

    return (PSA_SUCCESS);
}

/*
 * Set prediction resistance
 */
void cc3xx_hmac_drbg_set_prediction_resistance(cc3xx_hmac_drbg_context *ctx,
                                               int resistance)
{
    ctx->prediction_resistance = resistance;
}

/*
 * Set entropy length grabbed for seeding
 */
void cc3xx_hmac_drbg_set_entropy_len(cc3xx_hmac_drbg_context *ctx, size_t len)
{
    ctx->entropy_len = len;
}

/*
 * Set reseed interval
 */
void cc3xx_hmac_drbg_set_reseed_interval(cc3xx_hmac_drbg_context *ctx,
                                         int interval)
{
    ctx->reseed_interval = interval;
}

/*
 * HMAC_DRBG random function with optional additional data:
 * 10.1.2.5 (arabic) + 9.3 (Roman)
 */
psa_status_t cc3xx_hmac_drbg_random_with_add(void *p_rng, unsigned char *output,
                                             size_t out_len,
                                             const unsigned char *additional,
                                             size_t add_len)
{
    psa_status_t ret = PSA_ERROR_CORRUPTION_DETECTED;
    cc3xx_hmac_drbg_context *ctx = (cc3xx_hmac_drbg_context *)p_rng;
    size_t md_len = SHA256_BYTES;
    size_t left = out_len;
    unsigned char *out = output;

    /* II. Check request length */
    if (out_len > CC3XX_HMAC_DRBG_MAX_REQUEST)
        return (PSA_ERROR_INVALID_ARGUMENT);

    /* III. Check input length */
    if (add_len > CC3XX_HMAC_DRBG_MAX_INPUT)
        return (PSA_ERROR_INVALID_ARGUMENT);

    /* 1. (aka VII and IX) Check reseed counter and PR */
    if (ctx->f_entropy != NULL && /* For no-reseeding instances */
        (ctx->prediction_resistance == CC3XX_HMAC_DRBG_PR_ON ||
         ctx->reseed_counter > ctx->reseed_interval)) {
        if ((ret = cc3xx_hmac_drbg_reseed(ctx, additional, add_len)) !=
            PSA_SUCCESS)
            return (ret);

        add_len = 0; /* VII.4 */
    }

    /* 2. Use additional data if any */
    if (additional != NULL && add_len != 0) {
        if ((ret = cc3xx_hmac_drbg_update_ret(ctx, additional, add_len)) !=
            PSA_SUCCESS)
            goto exit;
    }

    /* 3, 4, 5. Generate bytes */
    while (left != 0) {
        size_t use_len = left > md_len ? md_len : left;

        if ((ret = cc_hmac_sha256_reset(&ctx->sha256_ctx)) != PSA_SUCCESS)
            goto exit;
        if ((ret = cc3xx_hash_update(&ctx->sha256_ctx, ctx->V, md_len)) !=
            PSA_SUCCESS)
            goto exit;
        if ((ret = cc_hmac_sha256_finish(&ctx->sha256_ctx, ctx->V)) !=
            PSA_SUCCESS)
            goto exit;

        memcpy(out, ctx->V, use_len);
        out += use_len;
        left -= use_len;
    }

    /* 6. Update */
    if ((ret = cc3xx_hmac_drbg_update_ret(ctx, additional, add_len)) !=
        PSA_SUCCESS)
        goto exit;

    /* 7. Update reseed counter */
    ctx->reseed_counter++;

exit:
    /* 8. Done */
    return (ret);
}

/*
 * HMAC_DRBG random function
 */
int cc3xx_hmac_drbg_random(void *p_rng, unsigned char *output, size_t out_len)
{
    int ret = PSA_ERROR_CORRUPTION_DETECTED;
    cc3xx_hmac_drbg_context *ctx = (cc3xx_hmac_drbg_context *)p_rng;

    ret = cc3xx_hmac_drbg_random_with_add(ctx, output, out_len, NULL, 0);

    return (ret);
}

/*
 *  This function resets HMAC_DRBG context to the state immediately
 *  after initial call of mbedtls_hmac_drbg_init().
 */
void cc3xx_hmac_drbg_free(cc3xx_hmac_drbg_context *ctx)
{
    if (ctx == NULL)
        return;

    cc3xx_hash_abort(&ctx->sha256_ctx);
    CC_PalMemSetZero(ctx, sizeof(cc3xx_hmac_drbg_context));
    ctx->reseed_interval = CC3XX_HMAC_DRBG_RESEED_INTERVAL;
}
