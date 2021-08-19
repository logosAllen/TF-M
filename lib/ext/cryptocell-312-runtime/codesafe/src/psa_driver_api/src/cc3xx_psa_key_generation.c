#include "cc3xx_psa_hash.h"
#include "cc3xx_internal_ecc_util.h"
#include "cc3xx_internal_rsa_util.h"
#include "cc3xx_internal_asn1_util.h"
#include "cc3xx_psa_key_generation.h"
#include "mbedtls/entropy_poll.h"
#include "psa/crypto.h"

#include "mbedtls_cc_ec_mont_edw_error.h"
#include "cc_ecc_internal.h"
#include "cc_pal_types.h"
#include "cc_pal_mem.h"
#include "cc_pal_abort.h"
#include "cc_common.h"
#include "cc_ecpki_error.h"

#include "cc_ecpki_ecdsa.h"
#include "cc_ecpki_build.h"
#include "cc_ecpki_domain.h"
#include "cc_ecpki_kg.h"
#include "cc_ecpki_local.h"
#include "cc_rsa_types.h"
#include "cc_rsa_kg.h"
#include "cc_rsa_error.h"
#include "rsa.h"
#include "rsa_public.h"
#include "rsa_private.h"
#include "pki.h"

#include "pka_ec_wrst.h"

#if defined(MBEDTLS_PLATFORM_C)
#include "mbedtls/platform.h"
#else
#include <stdlib.h>
#include <stdio.h>
#define mbedtls_printf printf
#define mbedtls_calloc calloc
#define mbedtls_free free
#endif

static int super_random(void *p_rng, unsigned char *output, size_t output_size)
{

    size_t olen;
    int err;
    err = mbedtls_hardware_poll(NULL, output, output_size, &olen);
    if (err != 0 || olen != output_size)
    {
        return err;
    }

    return 0;
}

/* Original function is ecp_wrst_gen_keypair_base */
static psa_status_t cc3xx_internal_gen_ecc_keypair(const psa_key_attributes_t *attributes,
                                                   uint8_t *key_buffer,
                                                   size_t key_buffer_size)
{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    psa_status_t ret;
    CCError_t rc;
    const CCEcpkiDomain_t *pDomain;
    CCEcpkiDomainID_t domainId;
    CCEcpkiUserPrivKey_t *pUserPrivKey;
    CCEcpkiUserPublKey_t *pUserPublKey;
    CCEcpkiPrivKey_t *pPrivKey;
    CCEcpkiKgTempData_t *pTempBuff = NULL;
    CCRndContext_t rndContext;
    CCRndState_t rndState;
    CCRndContext_t *pRndContext = &rndContext;
    uint32_t pTempBuffsize = sizeof(CCEcpkiKgTempData_t) +
                             sizeof(CCRndContext_t) +
                             sizeof(CCEcpkiUserPrivKey_t) +
                             sizeof(CCEcpkiUserPublKey_t);

    ret = cc3xx_ecc_psa_domain_to_cc_domain(key_type, key_bits, &domainId);
    if (ret != PSA_SUCCESS)
    {
        CC_PAL_LOG_ERR("Error - curve is not supported\n");
        return ret;
    }

    pDomain = CC_EcpkiGetEcDomain(domainId);
    if (NULL == pDomain)
    {
        CC_PAL_LOG_ERR("Error - domain id %d is not supported\n", domainId);
        return PSA_ERROR_NOT_SUPPORTED;
    }

    pTempBuff = mbedtls_calloc(1, pTempBuffsize);
    if (NULL == pTempBuff)
    {
        CC_PAL_LOG_ERR("Error - failed to allocate memory for temporary buffer\n");
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }

    pRndContext = (CCRndContext_t *)(pTempBuff + 1);
    pUserPrivKey = (CCEcpkiUserPrivKey_t *)(pRndContext + 1);
    pUserPublKey = (CCEcpkiUserPublKey_t *)(pUserPrivKey + 1);

    /* TODO: Change the context to the correct one */
    pRndContext->rndGenerateVectFunc = (CCRndGenerateVectWorkFunc_t)super_random;
    pRndContext->rndState = &rndState;

    pPrivKey = (CCEcpkiPrivKey_t *)&pUserPrivKey->PrivKeyDbBuff;

    rc = CC_EcpkiKeyPairGenerate(pRndContext, pDomain, pUserPrivKey, pUserPublKey, pTempBuff, NULL);

    if (rc != CC_SUCCESS)
    {
        CC_PAL_LOG_ERR("Error - Key generation ended with result: %d\n", rc);
        ret = cc3xx_ecc_cc_error_to_psa_error(rc);
        goto END;
    }

    /* TODO: Check if this is the correct representation, is is the correct order of bytes */
    CC_CommonReverseMemcpy(key_buffer, (uint8_t *)pPrivKey->PrivKey, PSA_BITS_TO_BYTES(key_bits));

    ret = PSA_SUCCESS;

END:
    CC_PalMemSetZero(pTempBuff, pTempBuffsize);
    mbedtls_free(pTempBuff);
    return ret;
}

static psa_status_t cc3xx_internal_gen_rsa_keypair(const psa_key_attributes_t *attributes,
                                                   uint8_t *key_buffer,
                                                   size_t key_buffer_size)
{
    CCError_t cc_err = CC_FAIL;
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    uint32_t pubExpSizeBits, mask;
    uint32_t keySizeWords; /* size of RSA modulus */
    CCRsaPubKey_t *pCcPubKey = NULL;
    CCRsaPrivKey_t *pCcPrivKey = NULL;
    CCRsaKgData_t *pKeyGenData = NULL;
    CCRndContext_t rndContext;
    CCRndState_t rndState;
    CCRndContext_t *pRndContext = &rndContext;
    uint32_t *d_buff;

    /* PSA apis say that the public exponent is 65537 */
    uint32_t pubExp = CC_RSA_KG_PUB_EXP_ALLOW_VAL_3;

    uint32_t keySizeBytes = CALC_FULL_BYTES(key_bits);
#define PUB_EXP_SIZE_IN_WORDS 1

#ifdef FIPS_CERTIFICATION
    CCRsaKgFipsContext_t FipsCtx;
#endif

    /* verifying the exponent has legal value (currently only 0x3,0x11 and 0x10001) */
    if (pubExp != CC_RSA_KG_PUB_EXP_ALLOW_VAL_1 &&
        pubExp != CC_RSA_KG_PUB_EXP_ALLOW_VAL_2 &&
        pubExp != CC_RSA_KG_PUB_EXP_ALLOW_VAL_3)
    {
        return PSA_ERROR_DATA_INVALID;
    }

    /*  check that the key size allowed by CRYS requirements  */
    if ((key_bits < CC3XX_RSA_MIN_VALID_KEYGEN_SIZE_VALUE_IN_BITS) ||
        (key_bits > CC3XX_RSA_MAX_VALID_KEYGEN_SIZE_VALUE_IN_BITS) ||
        (key_bits % CC_RSA_VALID_KEY_SIZE_MULTIPLE_VALUE_IN_BITS))
    {
        return PSA_ERROR_DATA_INVALID;
    }

    /* TODO: Change to the original RNG state */
    pRndContext->rndState = &rndState;

    cc_err = CC_RndSetGenerateVectorFunc(pRndContext, super_random);
    if (cc_err != CC_OK)
    {
        return cc3xx_rsa_cc_error_to_psa_error(cc_err);
    }

    /* allocate temp buffers */
    pCcPubKey = (CCRsaPubKey_t *)mbedtls_calloc(CALC_32BIT_WORDS_FROM_BYTES(sizeof(CCRsaPubKey_t)), sizeof(uint32_t));
    if (pCcPubKey == NULL)
    {
        cc_err = CC_OUT_OF_RESOURCE_ERROR;
        goto End;
    }
    pCcPrivKey = (CCRsaPrivKey_t *)mbedtls_calloc(CALC_32BIT_WORDS_FROM_BYTES(sizeof(CCRsaPrivKey_t)), sizeof(uint32_t));
    if (pCcPrivKey == NULL)
    {
        cc_err = CC_OUT_OF_RESOURCE_ERROR;
        goto End;
    }
    pKeyGenData = (CCRsaKgData_t *)mbedtls_calloc(CALC_32BIT_WORDS_FROM_BYTES(sizeof(CCRsaKgData_t)), sizeof(uint32_t));
    if (pKeyGenData == NULL)
    {
        cc_err = CC_OUT_OF_RESOURCE_ERROR;
        goto End;
    }

    d_buff = (uint32_t *)mbedtls_calloc(1, CALC_FULL_32BIT_WORDS(key_bits));
    if (d_buff == NULL)
    {
        cc_err = CC_OUT_OF_RESOURCE_ERROR;
        goto End;
    }

    /* get pub.exp size in bits */
    pubExpSizeBits = 32;
    mask = 1UL << 31;
    while ((pubExp & mask) == 0)
    {
        pubExpSizeBits--;
        mask >>= 1;
    }

    /* init sizes */
    pCcPubKey->nSizeInBits = key_bits;
    pCcPubKey->eSizeInBits = pubExpSizeBits;
    pCcPrivKey->nSizeInBits = key_bits;
    pCcPubKey->e[0] = pubExp;

    /* set params for non CRT */
    pCcPrivKey->OperationMode = CC_RSA_NoCrt; /* default mode */
    pCcPrivKey->PriveKeyDb.NonCrt.eSizeInBits = pCcPubKey->eSizeInBits;
    pCcPrivKey->PriveKeyDb.NonCrt.e[0] = pubExp;

    /* .....   calculate primes (P, Q) and nonCRT key (N, D) ..... */
    do
    {
        cc_err = RsaGenPandQ(
            pRndContext,
            key_bits,
            pubExpSizeBits,
            (uint32_t *)&pubExp,
            pKeyGenData);
        if (cc_err != CC_OK)
        {
            goto End;
        }

        /* calculate modulus n and private nonCRT exponent d */
        cc_err = RsaCalculateNandD(
            pCcPubKey,
            pCcPrivKey,
            pKeyGenData,
            key_bits / 2);

        if (cc_err != CC_OK)
        {
            goto End;
        }

        /* repeat the loop if D is too low */
    } while (cc_err == CC_RSA_GENERATED_PRIV_KEY_IS_TOO_LOW);

    /* calculate Barr. tag for modulus N */
    cc_err = PkiCalcNp(((RsaPubKeyDb_t *)(pCcPubKey->ccRSAIntBuff))->NP, /*out*/
                       pCcPubKey->n, key_bits);                          /*in*/

    if (cc_err != CC_OK)
    {
        goto End;
    }

    /* The NonCrt.d will be discarded when we caclulate the Crt parameterers so we need to keep it */
    CC_PalMemCopy(d_buff, pCcPrivKey->PriveKeyDb.NonCrt.d, keySizeBytes);

    /* calculate Barrett tags for P,Q and set into context */
    cc_err = PkiCalcNp(((RsaPrivKeyDb_t *)(pCcPrivKey->ccRSAPrivKeyIntBuff))->Crt.PP, /*out*/
                       pKeyGenData->KGData.p, key_bits / 2);                          /*in*/
    if (cc_err != CC_OK)
    {
        goto End;
    }
    cc_err = PkiCalcNp(((RsaPrivKeyDb_t *)(pCcPrivKey->ccRSAPrivKeyIntBuff))->Crt.QP, /*out*/
                       pKeyGenData->KGData.q, key_bits / 2);                          /*in*/
    if (cc_err != CC_OK)
    {
        goto End;
    }

    /* calculate CRT parameters */
    pCcPrivKey->OperationMode = CC_RSA_Crt;
    cc_err = RsaCalculateCrtParams(
        (uint32_t *)&pubExp, pubExpSizeBits,
        key_bits,
        pKeyGenData->KGData.p, pKeyGenData->KGData.q,
        pCcPrivKey->PriveKeyDb.Crt.dP,
        pCcPrivKey->PriveKeyDb.Crt.dQ,
        pCcPrivKey->PriveKeyDb.Crt.qInv);

    if (cc_err != CC_OK)
    {
        goto End;
    }

    CC_PalMemSetZero(key_buffer, key_buffer_size);
    cc_err = cc3xx_rsa_save_der_priv_key(key_buffer,
                                         key_buffer_size,
                                         pCcPubKey->n,
                                         pCcPubKey->e,
                                         d_buff,
                                         pKeyGenData->KGData.p,
                                         pKeyGenData->KGData.q,
                                         pCcPrivKey->PriveKeyDb.Crt.dP,
                                         pCcPrivKey->PriveKeyDb.Crt.dQ,
                                         pCcPrivKey->PriveKeyDb.Crt.qInv,
                                         keySizeBytes);

    if (cc_err != CC_OK)
    {
        CC_PalMemSetZero(key_buffer, key_buffer_size);
    }

End:
    /* zeroing temp buffers  */
    CC_PalMemSetZero(d_buff, keySizeBytes);
    CC_PalMemSetZero(pCcPrivKey, sizeof(CCRsaPrivKey_t));
    CC_PalMemSetZero(pCcPubKey, sizeof(CCRsaPubKey_t));
    CC_PalMemSetZero(pKeyGenData, sizeof(CCRsaKgData_t));

    mbedtls_free(d_buff);
    mbedtls_free(pCcPrivKey);
    mbedtls_free(pCcPubKey);
    mbedtls_free(pKeyGenData);

    return cc3xx_rsa_cc_error_to_psa_error(cc_err);
}

psa_status_t cc3xx_psa_generate_key(
    const psa_key_attributes_t *attributes,
    uint8_t *key_buffer, size_t key_buffer_size, size_t *key_buffer_length)
{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    CCRndState_t rndState;
    psa_status_t err = PSA_ERROR_NOT_SUPPORTED;

    if (key_buffer_size < PSA_BITS_TO_BYTES(key_bits))
    {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    if (PSA_KEY_TYPE_IS_KEY_PAIR(key_type))
    {
        if (PSA_KEY_TYPE_IS_ECC(key_type))
        {
            err = cc3xx_internal_gen_ecc_keypair(attributes,
                                                 key_buffer,
                                                 key_buffer_size);
        }
        else if (PSA_KEY_TYPE_IS_RSA(key_type))
        {
            err = cc3xx_internal_gen_rsa_keypair(attributes,
                                                 key_buffer,
                                                 key_buffer_size);
        }
    }

    return err;
}

psa_status_t cc3xx_psa_export_public_key(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    uint8_t *data, size_t data_size, size_t *data_length)
{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    CCEcpkiUserPrivKey_t pUserPrivKey;
    CCEcpkiUserPublKey_t pUserPublKey;
    psa_status_t err;
    CCError_t cc_err;

    if (PSA_KEY_TYPE_IS_ECC(key_type) && PSA_KEY_TYPE_IS_PUBLIC_KEY(key_type) )
        {
            err = cc3xx_ecc_psa_priv_to_cc_priv(key_type,
                                                key_bits,
                                                key_buffer,
                                                key_buffer_size,
                                                &pUserPrivKey);

            if (err != PSA_SUCCESS)
            {
                return err;
            }

            err = cc3xx_ecc_cc_priv_to_cc_publ(&pUserPrivKey, &pUserPublKey);
            if (err != PSA_SUCCESS)
            {
                return err;
            }

            err = cc3xx_ecc_cc_pub_to_psa_publ(&pUserPublKey, data, data_size);
            return err;
        }
    else if (PSA_KEY_TYPE_IS_RSA(key_type) && PSA_KEY_TYPE_IS_PUBLIC_KEY(key_type) )
        {
            err = cc3xx_rsa_psa_priv_to_psa_publ((uint8_t *)key_buffer, key_buffer_size, data, data_size);
            return err;
        }

    return PSA_ERROR_NOT_SUPPORTED;
}

psa_status_t cc3xx_psa_import_key(
    const psa_key_attributes_t *attributes,
    const uint8_t *key_buffer, size_t key_buffer_size,
    uint8_t *data, size_t data_size, size_t *data_length)
{
    psa_key_type_t key_type = psa_get_key_type(attributes);
    psa_key_type_t key_bits = psa_get_key_bits(attributes);
    CCEcpkiUserPrivKey_t pUserPrivKey;
    CCEcpkiUserPublKey_t pUserPublKey;
    psa_status_t err;
    CCError_t cc_err;

    if (key_buffer_size > data_size)
    {
        return PSA_ERROR_BUFFER_TOO_SMALL;
    }

    if (PSA_KEY_TYPE_IS_ECC(key_type))
    {
        CC_PalMemCopy(data, key_buffer, key_buffer_size);
        return PSA_SUCCESS;
    }
    else if (PSA_KEY_TYPE_IS_RSA(key_type))
    {
        CC_PalMemCopy(data, key_buffer, key_buffer_size);
        return PSA_SUCCESS;
    }

    return PSA_ERROR_NOT_SUPPORTED;
}
