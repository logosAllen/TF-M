#include "cc3xx_internal_drbg_util.h"
#include "cc3xx_psa_ctr_drbg.h"
#include "cc3xx_internal_entropy.h"
#include "cc3xx_psa_hmac_drbg.h"
#include "cc_common.h"
#include "cc_common_math.h"
#include "cc_ecpki_types.h"
#include "cc_pal_mem.h"
#include "cc_rnd_common.h"
#include "cc_common_math.h"
#include "psa/crypto.h"

cc3xx_ctr_drbg_context global_ctr_drbg_ctx;
cc3xx_entropy_context global_entropy_ctx;

cc3xx_entropy_context global_entropy_ctx_hmac;
cc3xx_hmac_drbg_context global_hmac_drbg_ctx;

size_t cc3xx_ctr_drbg_initialized;
size_t cc3xx_hmac_drbg_initialized;

psa_status_t cc3xx_ctr_drbg_get_ctx(CCRndContext_t *rnd_ctx)
{

    int error;

    if (cc3xx_ctr_drbg_initialized != CC3XX_CTR_DRBG_INITIALIZED) {
        CC_PalMemSetZero(&global_ctr_drbg_ctx, sizeof(cc3xx_ctr_drbg_context));
        CC_PalMemSetZero(&global_entropy_ctx, sizeof(cc3xx_entropy_context));

        cc3xx_ctr_drbg_init(&global_ctr_drbg_ctx);
        cc3xx_entropy_init(&global_entropy_ctx);

        error = cc3xx_ctr_drbg_seed(&global_ctr_drbg_ctx, cc3xx_entropy_func,
                                    &global_entropy_ctx, NULL, 0);
        if (error != 0) {
            return PSA_ERROR_GENERIC_ERROR;
        }

        cc3xx_ctr_drbg_initialized = CC3XX_CTR_DRBG_INITIALIZED;
    }

    rnd_ctx->rndState = &global_ctr_drbg_ctx;
    rnd_ctx->entropyCtx = &global_entropy_ctx;

    error = CC_RndSetGenerateVectorFunc(rnd_ctx, cc3xx_ctr_drbg_random);
    if (error != 0) {
        cc3xx_ctr_drbg_initialized = 0;
        return PSA_ERROR_GENERIC_ERROR;
    }

    return PSA_SUCCESS;
}

psa_status_t cc3xx_hmac_drbg_init_with_params(const uint8_t *hash,
                                              size_t hash_len,
                                              const uint8_t *key_buffer,
                                              size_t key_len,
                                              const CCEcpkiDomain_t *pDomain)
{

    int error;
    /* This seed should be double the size of the maximum order size to store
     * the hash +  */
    uint8_t seed_buff[CC_ECPKI_MODUL_MAX_LENGTH_IN_WORDS * 4 * 2];
    size_t hash_bits = PSA_BYTES_TO_BITS(hash_len);
    size_t hash_bytes_used = 0;
    const mbedtls_md_info_t *md_info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    if (hash_len > sizeof(seed_buff)) {
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    if (cc3xx_hmac_drbg_initialized != CC3XX_HMAC_DRBG_INITIALIZED) {

        cc3xx_hmac_drbg_init(&global_hmac_drbg_ctx);

        CC_PalMemCopy(seed_buff, hash, hash_len);

        if (hash_bits > pDomain->ordSizeInBits) {
            CC_CommonShiftRightVector(&seed_buff[0], hash_bits,
                                      hash_bits - pDomain->ordSizeInBits);
            hash_bytes_used = PSA_BITS_TO_BYTES(pDomain->ordSizeInBits);
        } else {
            hash_bytes_used = hash_len;
        }

        if (hash_bytes_used + key_len > sizeof(seed_buff)) {
            return PSA_ERROR_INSUFFICIENT_MEMORY;
        }

        /* FIXME: A test is needed to verify that the seed_buff < pDomain->ecR */
        CC_PalMemCopy(seed_buff + hash_bytes_used, seed_buff, hash_bytes_used);

        CC_PalMemCopy(seed_buff, key_buffer, key_len);

        error = cc3xx_hmac_drbg_seed_buf(&global_hmac_drbg_ctx, seed_buff,
                                         hash_bytes_used * 2);
        if (error != 0) {
            return PSA_ERROR_GENERIC_ERROR;
        }

        cc3xx_hmac_drbg_initialized = CC3XX_HMAC_DRBG_INITIALIZED;
    }

    return PSA_SUCCESS;
}

psa_status_t cc3xx_hmac_drbg_get_ctx(CCRndContext_t *rnd_ctx)
{

    int error;

    if (cc3xx_hmac_drbg_initialized != CC3XX_HMAC_DRBG_INITIALIZED) {
        return PSA_ERROR_GENERIC_ERROR;
    }

    rnd_ctx->rndState = &global_hmac_drbg_ctx;
    rnd_ctx->entropyCtx = &global_entropy_ctx;

    error = CC_RndSetGenerateVectorFunc(rnd_ctx, cc3xx_hmac_drbg_random);
    if (error != 0) {
        cc3xx_hmac_drbg_initialized = 0;
        return PSA_ERROR_GENERIC_ERROR;
    }

    return PSA_SUCCESS;
}
