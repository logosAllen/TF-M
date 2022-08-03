/*
 * Copyright (c) 2022, Arm Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "cc_pal_mem.h"
#include "cc_pal_mutex.h"
#include "cc_pal_abort.h"
#include "cc_common_math.h"
#include "cc_common.h"
#include "cc_ecpki_types.h"
#include "cc_ecpki_error.h"
#include "cc_ecpki_local.h"
#include "pka_ec_wrst.h"
#include "pki.h"
#include "ec_wrst_error.h"
#include "ec_wrst.h"
#include "pka_ec_wrst_glob_regs.h"
#include "pka_ec_wrst_dsa_sign_regs.h"

#define WRST_MAX_KEY_BIT 521
#define WRST_MAX_KEY_BYTES (ROUNDUP_BITS_TO_BYTES(WRST_MAX_KEY_BIT))
#define WRST_MAX_KEY_WORDS (CALC_FULL_32BIT_WORDS(WRST_MAX_KEY_BIT))

/* The temp buffer needs (OrderSizeInWords + 1) for the temp key
 * and (OrderSizeInWords + 1) * 8 for the naf (in words). */
#define WRST_TEMP_BUFF_WORDS ((WRST_MAX_KEY_WORDS + 1) * 9)


static bool buff_uint32_is_zero(uint32_t *buff, size_t buff_size){

        while(buff_size > 0){
            buff_size--;

            if(buff[buff_size] != 0){
                return false;
            }
        }

        return true;
}



CEXPORT_C CCError_t EcWrstPrivateKeyValid(const CCEcpkiDomain_t  *pDomain,
                                          const uint8_t *privKey,
                                          size_t privKeySize)
{
    CCError_t cc_err = CC_FATAL_ERROR;
    CCCommonCmpCounter_t cmpRes;
    uint32_t temp_buff[WRST_TEMP_BUFF_WORDS];

    uint32_t cc_pub_key_X[WRST_MAX_KEY_WORDS];
    uint32_t cc_pub_key_Y[WRST_MAX_KEY_WORDS];
    uint32_t cc_priv_key[WRST_MAX_KEY_WORDS];
    size_t   cc_priv_key_words = CALC_32BIT_WORDS_FROM_BYTES(privKeySize);;

    if(privKey == NULL || cc_priv_key_words > WRST_MAX_KEY_WORDS){
        return CC_ECPKI_BUILD_KEY_INVALID_PRIV_KEY_IN_PTR_ERROR;
    }

    /* loading the private key (little endian)*/
    cc_err = CC_CommonConvertMsbLsbBytesToLswMswWords(cc_priv_key,
                                                      sizeof(cc_priv_key),
                                                      privKey,
                                                      privKeySize);
    if (cc_err != CC_OK){
            goto End;
    }

    /* Make sure that the private key does not only contain zeros */
    if(buff_uint32_is_zero(cc_priv_key, cc_priv_key_words)){
        cc_err = CC_ECPKI_BUILD_KEY_INVALID_PRIV_KEY_IN_PTR_ERROR;
        goto End;
    }

    /* Check that the private key is smaller than the order of the generator */
    cmpRes = CC_CommonCmpLsWordsUnsignedCounters(cc_priv_key,
                                                 cc_priv_key_words,
                                                 pDomain->ecR,
                                                 CALC_FULL_32BIT_WORDS(pDomain->ordSizeInBits));

    if (cmpRes != CC_COMMON_CmpCounter2GreaterThenCounter1) {
            cc_err = CC_ECPKI_BUILD_KEY_INVALID_PRIV_KEY_DATA_ERROR;
            goto End;
    }

    /* Export the public key */
    cc_err = PkaEcWrstScalarMult(pDomain,
                                 cc_priv_key,
                                 cc_priv_key_words,
                                 pDomain->ecGx,
                                 pDomain->ecGy,
                                 cc_pub_key_X,
                                 cc_pub_key_Y,
                                 temp_buff);
    if (cc_err != CC_OK){
            goto End;
    }

    /* Check that the resulted public key is on the curve */
    cc_err = EcWrstInitPubKey(pDomain,
                              cc_pub_key_X,
                              cc_pub_key_Y,
                              CC_EC_PointUncompressed);
    if (cc_err != CC_OK){
            goto End;
    }


    End:
    CC_PalMemSetZero(cc_priv_key, sizeof(cc_priv_key));
    CC_PalMemSetZero(cc_pub_key_X, sizeof(cc_pub_key_X));
    CC_PalMemSetZero(cc_pub_key_Y, sizeof(cc_pub_key_Y));
    CC_PalMemSetZero(temp_buff, sizeof(temp_buff));

    return cc_err;
}
