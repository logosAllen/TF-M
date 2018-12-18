/*
 * attest_token.c
 *
 * Copyright 2018, Laurence Lundblade
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above
 * copyright notice, this list of conditions and the following
 * disclaimer in the documentation and/or other materials provided
 * with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 * contributors may be used to endorse or promote products derived
 * from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL THE
 * COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 * INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
 * STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED
 * OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "attest_token.h"
#include "qcbor.h"
#include "t_cose_sign1.h"
#include "useful_vec.h"
#include "token_main.h"


/*
 Outline of what there is to do

 start signing operation
 - Create encoder context
 - Write Headers
 - - Protected Header
 - - - Algorithm ID
 - - Unprotected Headers
 - - - Key ID
 - Open Payload bstr
 - - Write payload data… lots of it…
 - - Get bstr back and hash
 - Compute signature
 - - Create a separate encoder context for Sig_structure
 - - - Encode context
 - - - Encode protected headers
 - - - Encode two empty bstr
 - - - Add one more empty bstr
 - - - Close it off
 - - Hash all but last two bytes
 - - Get payload bstr ptr and length
 - - Hash payload
 - - Run ECDSA
 - Write signature
 - Close it out
 */


enum attest_token_err_t t_cose_err_to_attest_err(enum t_cose_err_t err)
{
    switch(err) {

    case T_COSE_ERR_PSA_SUCCESS:
        return ATTEST_TOKEN_ERR_SUCCESS;

    case T_COSE_ERR_UNSUPPORTED_HASH:
        return ATTEST_TOKEN_ERR_HASH_UNAVAILABLE;

        /* TODO: fill in more of these */

    default:
        /* A lot of the errors are not mapped because they
           are primarily internal errors that should never
           happen. They end up here */
        return ATTEST_TOKEN_ERR_GENERAL;
    }
}


#if T_COSE_KEY_SELECT_TEST != ATTEST_TOKEN_KEY_SELECT_TEST
#error KEY_SELECT_TEST not identical for T_COSE and ATTEST_TOKEN
#endif

/*
 See attest_token.h
 */
enum attest_token_err_t attest_token_start(struct attest_token_ctx *me,
                                           uint32_t opt_flags,
                                           int32_t key_select,
                                           int32_t alg_select,
                                           psa_outvec out_buf)
{
    /* approximate stack usage on 32-bit machine: 4 bytes */
    enum t_cose_err_t cose_return_value;
    enum attest_token_err_t return_value;

    /* Remember some of the configuration values */
    me->opt_flags  = opt_flags;
    me->key_select = key_select;

    /* Spin up the CBOR encoder */
    QCBOREncode_Init(&(me->cbor_enc_ctx), useful_vec_2_UsefulBuf(out_buf));


    /* Initialize COSE signer. This will cause the cose headers to
     be encoded and written into out_buf using me->cbor_enc_ctx
     */
    cose_return_value = t_cose_sign1_init(&(me->signer_ctx),
                                          opt_flags &
                                            TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                                          alg_select,
                                          key_select,
                                          &(me->cbor_enc_ctx));
    if(cose_return_value) {
        return_value = t_cose_err_to_attest_err(cose_return_value);
        goto Done;
    }

    /* Open the payload-wrapping bstr */
    QCBOREncode_BstrWrap(&(me->cbor_enc_ctx));

    QCBOREncode_OpenMap(&(me->cbor_enc_ctx));

    return_value = ATTEST_TOKEN_ERR_SUCCESS;

Done:
    return return_value;
}

/*
 See attest_token.h
 */
QCBOREncodeContext *attest_token_borrow_cbor_cntxt(struct attest_token_ctx *me)
{
    return &(me->cbor_enc_ctx);
}

/*
 See attest_token.h
 */
void attest_token_add_integer(struct attest_token_ctx *me,
                              int32_t label,
                              int64_t Value)
{
    QCBOREncode_AddInt64ToMapN(&(me->cbor_enc_ctx), label, Value);
}

/*
 See attest_token.h
 */
void attest_token_add_bstr(struct attest_token_ctx *me,
                           int32_t label,
                           psa_invec bstr)
{
    QCBOREncode_AddBytesToMapN(&(me->cbor_enc_ctx),
                               label,
                               useful_vec_2_UsefulBufC(bstr));
}

/*
 See attest_token.h
 */
void attest_token_add_tstr(struct attest_token_ctx *me,
                           int32_t label,
                           psa_invec bstr)
{
    QCBOREncode_AddTextToMapN(&(me->cbor_enc_ctx),
                              label,
                              useful_vec_2_UsefulBufC(bstr));
}

/*
 See attest_token.h
 */
void attest_token_add_encoded(struct attest_token_ctx *me,
                              int32_t label,
                              psa_invec encoded)
{
    QCBOREncode_AddEncodedToMapN(&(me->cbor_enc_ctx),
                                 label,
                                 useful_vec_2_UsefulBufC(encoded));
}

/*
 See attest_token.h
 */
enum attest_token_err_t attest_token_finish(struct attest_token_ctx *me,
                                            psa_invec *completed_token)
{
    /* approximate stack usage on 32-bit machine: 4 + 4 + 8 + 8 = 24 */
    enum attest_token_err_t return_value = ATTEST_TOKEN_ERR_SUCCESS;
    /* The payload with all the claims that is signed */
    UsefulBufC              token_payload_ub;
    /* The completed and signed encoded cose_sign1 */
    UsefulBufC              completed_token_ub;
    QCBORError              qcbor_result;
    enum t_cose_err_t       cose_return_value;

    QCBOREncode_CloseMap(&(me->cbor_enc_ctx));

    /* Close off the payload-wrapping bstr. This gives us back the pointer
     and length of the payload that needs to be hashed as part of the signature
     */
    QCBOREncode_CloseBstrWrap(&(me->cbor_enc_ctx), &token_payload_ub);

    /* Finish off the cose signature. This does all the interesting work of
     hashing and signing */
    cose_return_value =
        t_cose_sign1_finish(&(me->signer_ctx),
                            UsefulBufC_2_useful_vec(token_payload_ub));
    if(cose_return_value) {
        /* Main errors are invoking the hash or signature */
        return_value = t_cose_err_to_attest_err(cose_return_value);
        goto Done;
    }

    /* Close off the CBOR encoding and return the completed token */
    qcbor_result = QCBOREncode_Finish(&(me->cbor_enc_ctx), &completed_token_ub);
    if(qcbor_result == QCBOR_ERR_BUFFER_TOO_SMALL) {
        return_value = ATTEST_TOKEN_ERR_TOO_SMALL;
    } else if (qcbor_result != QCBOR_SUCCESS) {
        /* likely from array not closed, too many closes, ... */
        return_value = ATTEST_TOKEN_ERR_CBOR_FORMATTING;
    } else {
        *completed_token = UsefulBufC_2_useful_vec(completed_token_ub);
    }

Done:
    return return_value;
}

