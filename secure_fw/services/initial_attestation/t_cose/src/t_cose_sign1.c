/*
 t_cose_sign1.c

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

#include "t_cose_sign1.h"
#include "qcbor.h"
#include "useful_vec.h"
#include "t_cose_defines.h"
#include "psa_crypto.h"


/*
 A small wrapper around the signing function to a) map cose alg IDs to
 TF-M alg IDs, b) map crypto errors to t_cose errors, c) have inputs
 and outputs be psa_invec and psa_outvec and d) to deal with key
 selection and e) provide the short-ciruit debug option that fakes a
 signature.
 */
static inline enum t_cose_err_t public_key_sign(int32_t cose_alg_id,
                                                int32_t key_select,
                                                psa_invec hash_to_sign,
                                                psa_outvec signature_buffer,
                                                psa_invec *signature)
{
    enum t_cose_err_t   return_value;
    psa_status_t        result_value;

    const size_t sig_size = t_cose_signature_size(cose_alg_id);

    if(sig_size > signature_buffer.len) {
        return T_COSE_ERR_SIG_BUFFER_SIZE;
    }

    result_value = psa_asymmetric_sign(/* TODO: key select */
                                       0,
                                       /* TODO: algorithm select */
                                       0,
                                       /* bytes to sign */
                                       hash_to_sign.base,
                                       hash_to_sign.len,
                                       NULL,
                                       /* No salt */
                                       0,
                                       /* Buffer destination for sig */
                                       signature_buffer.base,
                                       signature_buffer.len,
                                       /* length of completed sig */
                                       &(signature->len));
    signature->base = signature_buffer.base;
    /* TODO: error processing  */
    return_value = PSA_SUCCESS;

    return return_value;
}




/* This creates the short-circut signature that is a
 concatenation of hashes up to the expected size of the
 signature. This is a test mode only
 */
static inline enum t_cose_err_t short_circuit_sign(int32_t cose_alg_id,
                                                   psa_invec hash_to_sign,
                                                   psa_outvec signature_buffer,
                                                   psa_invec *signature)
{
    enum t_cose_err_t return_value;

    const size_t sig_size = t_cose_signature_size(cose_alg_id);

    if(sig_size > signature_buffer.len) {
        return T_COSE_ERR_SIG_BUFFER_SIZE;
    }

    for(size_t t = 0; t < sig_size; t += hash_to_sign.len) {
        size_t r = sig_size - t;
        if(r > hash_to_sign.len) {
            r = hash_to_sign.len;
        }
        memcpy(signature_buffer.base + t, hash_to_sign.base, r);
    }
    signature->base = signature_buffer.base;
    signature->len = sig_size;
    return_value = PSA_SUCCESS;

    return return_value;
}





/*
 A small wrapper around the hash function to a) map cose alg IDs to
 TF-M alg IDs, b) map crypto errors to t_cose errors, c) have inputs
 and outputs be psa_invec and psa_outvec.
 */
struct hash_wrap {
    psa_status_t         status;
    psa_hash_operation_t operation;
};

/*
 Convert COSE algorithm ID to a PSA algorithm ID

 Returns PSA_ALG_MD4 on error as MD4 will never be used.
 */
static inline psa_algorithm_t cose_hash_alg_id_to_psa(int32_t cose_hash_alg_id)
{
    switch(cose_hash_alg_id) {

    case COSE_ALG_SHA256_PROPRIETARY:
        return PSA_ALG_SHA_256;
    default:
        return PSA_ALG_MD4;
    }
}


/*
 The psa_hash functions are wrapped in a small way here to a) map from
 cose algorithm IDs to psa IDs, b) map hash errors to T_COSE_ errors,
 c) have the inputs and outputs be psa_invec and psa_outvec
 */
static inline enum t_cose_err_t hash_wrap_start(struct hash_wrap *hash_ctx,
                                                int32_t cose_hash_alg_id)
{
    psa_status_t result;

    result = psa_hash_start(&hash_ctx->operation,
                            cose_hash_alg_id_to_psa(cose_hash_alg_id));
    if(result == PSA_ERROR_NOT_SUPPORTED) {
        return T_COSE_ERR_UNSUPPORTED_HASH;
    } else if(result == PSA_SUCCESS) {
        hash_ctx->status = PSA_SUCCESS;
        return T_COSE_ERR_PSA_SUCCESS;
    } else {
        return T_COSE_ERR_HASH_GENERAL_FAIL;
    }
}

static inline void hash_wrap_update(struct hash_wrap *hash_ctx, psa_invec in)
{
    if(hash_ctx->status == PSA_SUCCESS) {
        hash_ctx->status = psa_hash_update(&hash_ctx->operation,
                                           in.base,
                                           in.len);
    }
}

static inline enum t_cose_err_t hash_wrap_finish(struct hash_wrap *hash_ctx,
                                                 psa_outvec buf,
                                                 psa_invec *r)
{
    psa_status_t result;

    if(hash_ctx->status == PSA_SUCCESS) {
        result = psa_hash_finish(&hash_ctx->operation,
                                 buf.base,
                                 buf.len,
                                 &(r->len));
        if(result == PSA_SUCCESS) {
            r->base = buf.base;
            return T_COSE_ERR_PSA_SUCCESS;
        } else if(result == PSA_ERROR_BUFFER_TOO_SMALL) {
            return T_COSE_ERR_HASH_BUFFER_SIZE;
        } else {
            return T_COSE_ERR_HASH_GENERAL_FAIL;
        }
    } else {
        return T_COSE_ERR_HASH_GENERAL_FAIL;
    }
}




/*
 Returns ID of hash algorithm for a particular signature algorithm

 returns UINT32_MAX on error
 */
static inline int hash_alg_id_from_sig_alg_id(int32_t cose_sig_alg_id)
{
    /* if other hashes, particularly those that output bigger hashes
     are added here, tbs_hash_storage in xxx must be increased
     t_cose_sign1_finish.
     */
    switch(cose_sig_alg_id) {

    case COSE_ALG_ES256:
        return COSE_ALG_SHA256_PROPRIETARY;

    default:
        return UINT32_MAX;
    }
}


#define MAX_ENCODED_COSE_KEY_SIZE \
    1 + /* 1 byte to encode map */ \
    2 + /* 2 bytes to encode key type */ \
    2 + /* 2 bytes to encode cureve */ \
    2 * (32 + 1 + 2) /* the X and Y coordinates at 32 bytes each */

/*
 Get the kid (Key ID) which is the SHA-256 hash of the pub key as a COSE_Key
 */
static inline enum t_cose_err_t get_keyid(int32_t cose_alg_id,
                                          int32_t key_select,
                                          psa_outvec key_id_storage,
                                          psa_invec *key_id)
{
    enum t_cose_err_t           return_value = 0;
    QCBORError                  result_value;
    struct hash_wrap            hash_ctx;
    UsefulBufC                  encoded_cose_key;
    QCBOREncodeContext          cbor_encode_ctx;
    UsefulBuf_MAKE_STACK_UB(    cose_key_storage, MAX_ENCODED_COSE_KEY_SIZE);
    UsefulBufC                  key_x_coordinate;
    UsefulBufC                  key_y_coordinate;

    /* TODO: actually get the public key */
    key_x_coordinate =
        UsefulBuf_FROM_SZ_LITERAL("xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx");
    key_y_coordinate =
        UsefulBuf_FROM_SZ_LITERAL("yyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyy");

    QCBOREncode_Init(&cbor_encode_ctx, cose_key_storage);
    QCBOREncode_OpenMap(&cbor_encode_ctx);
    QCBOREncode_AddInt64ToMapN(&cbor_encode_ctx,
                               COSE_KEY_KTY,
                               COSE_KEY_TYPE_EC2);
    QCBOREncode_AddInt64ToMapN(&cbor_encode_ctx,
                               COSE_KEY_CRV,
                               COSE_ELLIPTIC_CURVE_P_256);
    QCBOREncode_AddBytesToMapN(&cbor_encode_ctx,
                               COSE_KEY_X_COORDINATE,
                               key_x_coordinate);
    QCBOREncode_AddBytesToMapN(&cbor_encode_ctx,
                               COSE_KEY_Y_COORDINATE,
                               key_y_coordinate);
    QCBOREncode_CloseMap(&cbor_encode_ctx);

    result_value = QCBOREncode_Finish(&cbor_encode_ctx, &encoded_cose_key);
    if(result_value) {
        /* Mainly means that the COSE_Key was too big */
        return_value = T_COSE_ERR_PROTECTED_HEADERS;
        goto Done;
    }

    return_value = hash_wrap_start(&hash_ctx, COSE_ALG_SHA256_PROPRIETARY);
    if(return_value) {
        goto Done;
    }
    hash_wrap_update(&hash_ctx, UsefulBufC_2_useful_vec(encoded_cose_key));
    return_value = hash_wrap_finish(&hash_ctx, key_id_storage, key_id);

Done:
    return return_value;
}


/*

 Format of TBS bytes

 Sig_structure = [
   context : "Signature" / "Signature1" / "CounterSignature",
   body_protected : empty_or_serialized_map,
   ? sign_protected : empty_or_serialized_map,
   external_aad : bstr,
   payload : bstr
 ]
 */


/*
 This is the size of the first part of the CBOR encoded
 TBS bytes. It is around 20 bytes. See create_tbs_hash()
 */
#define T_COSE_SIZE_OF_TBS \
    1 + /* For opening the array */ \
    sizeof(COSE_SIG_CONTEXT_STRING_SIGNATURE1) + /* "Signature1" */ \
    2 + /* Overhead for encoding string */ \
    T_COSE_SIGN1_MAX_PROT_HEADER + /* entire protected headers */ \
    3 * ( /* 3 NULL bstrs for fields not used */ \
        1 /* size of a NULL bstr */  \
    )

/*
 Creates the hash of the to-be-signed (TBS) bytes for COSE

 Possible errors:
  - Something gone wrong with hashing
  - Protected headers too big
 */

static inline enum t_cose_err_t create_tbs_hash(psa_outvec hash_storage,
                                                int32_t cose_alg_id,
                                                psa_invec *hash_result,
                                                psa_invec protected_headers,
                                                psa_invec payload)
{
    /* approximate stack use on 32-bit machine:
       4 + 8 + 100 + 20 + 4 + 8 = 144 */

    enum t_cose_err_t         return_value = 0;
    UsefulBufC                tbs_first_part;
    QCBOREncodeContext        cbor_encode_ctx;
    UsefulBuf_MAKE_STACK_UB(  TBS_first_part_storage, T_COSE_SIZE_OF_TBS);
    psa_status_t              result_value;
    struct hash_wrap          hash_ctx;

    /* This builds the CBOR-format to-be-signed bytes */
    QCBOREncode_Init(&cbor_encode_ctx, TBS_first_part_storage);
    QCBOREncode_OpenArray(&cbor_encode_ctx);
    /* context */
    QCBOREncode_AddSZString(&cbor_encode_ctx,
                            COSE_SIG_CONTEXT_STRING_SIGNATURE1);
    /* body_protected */
    QCBOREncode_AddBytes(&cbor_encode_ctx,
                         useful_vec_2_UsefulBufC(protected_headers));
    /* sign_protected */
    QCBOREncode_AddBytes(&cbor_encode_ctx, NULLUsefulBufC);
    /* external_aad */
    QCBOREncode_AddBytes(&cbor_encode_ctx, NULLUsefulBufC);
    /* fake payload */
    QCBOREncode_AddBytes(&cbor_encode_ctx, NULLUsefulBufC);
    QCBOREncode_CloseArray(&cbor_encode_ctx);

    /* get the result and convert it to psa_invec representation */
    result_value = QCBOREncode_Finish(&cbor_encode_ctx, &tbs_first_part);
    if(result_value) {
        /* Mainly means that the protected_headers were too big
         (which should never happen */
        return_value = T_COSE_ERR_PROTECTED_HEADERS;
        goto Done;
    }
    psa_invec tbs_first_part_invec = UsefulBufC_2_useful_vec(tbs_first_part);


    /* Start the hashing */
    return_value = hash_wrap_start(&hash_ctx,
                                   hash_alg_id_from_sig_alg_id(cose_alg_id));
    if(return_value) {
        goto Done;
    }

    /* Hash the first part of the TBS. Take all but the last two
     bytes. The last two bytes are the fake payload from above. It is
     replaced by the real payload which is hashed next. The fake
     payload is needed so the array count is right. This is one of the
     main things that make it possible to implement with one buffer
     for the whole cose sign1.
     */
    hash_wrap_update(&hash_ctx,
                     useful_vec_head(tbs_first_part_invec,
                                     tbs_first_part_invec.len - 2));

    /* Hash the payload */
    hash_wrap_update(&hash_ctx, payload);

    /* Finish the hash and set up to return it */
    return_value = hash_wrap_finish(&hash_ctx, hash_storage, hash_result);

Done:
    return return_value;
}


/*
 Makes the protected headers for COSE.

 returns USEFUL_VEC_NULL_INVEC if header_storage was too small See
 also definition of T_COSE_SIGN1_MAX_PROT_HEADER
 */
static inline psa_invec make_protected_header(int32_t algorithm_id,
                                              psa_outvec header_storage)
{
    /* approximate stack use on 32-bit machine: 8 + 4 + 100 = 112 */
    UsefulBufC         protected_headers;
    QCBORError         result_value;
    QCBOREncodeContext cbor_encode_ctx;
    psa_invec          return_value;

    QCBOREncode_Init(&cbor_encode_ctx, useful_vec_2_UsefulBuf(header_storage));
    QCBOREncode_OpenMap(&cbor_encode_ctx);
    QCBOREncode_AddInt64ToMapN(&cbor_encode_ctx,
                               COSE_HEADER_PARAM_ALG,
                               algorithm_id);
    QCBOREncode_CloseMap(&cbor_encode_ctx);
    result_value = QCBOREncode_Finish(&cbor_encode_ctx, &protected_headers);

    if(result_value == QCBOR_SUCCESS) {
        return_value = UsefulBufC_2_useful_vec(protected_headers);
    } else {
        return_value = USEFUL_VEC_NULL_INVEC;
    }

    return  return_value;
}


/*
 See t_cose_sign1.h
 */
enum t_cose_err_t t_cose_sign1_init(struct t_cose_sign1_ctx *me,
                                    bool short_circuit_sign,
                                    int32_t cose_alg_id,
                                    int32_t key_select,
                                    QCBOREncodeContext *cbor_encode_ctx)
{
    int                         hash_alg;
    enum t_cose_err_t           return_value;
    USEFUL_VEC_MAKE_STACK_UV(   kid_storage, PSA_HASH_SIZE(PSA_ALG_SHA_256));
    psa_invec                   kid;

    /* Check the cose_alg_id now as an early error check even
     though it is not used until later. */
    hash_alg = hash_alg_id_from_sig_alg_id(cose_alg_id);
    if(hash_alg == UINT32_MAX) {
        return T_COSE_ERR_UNKNOWN_SIGNING_ALG;
    }

    /* Remember all the parameters in the context */
    me->cose_algorithm_id   = cose_alg_id;
    me->key_select          = key_select;
    me->short_circuit_sign  = short_circuit_sign;
    me->cbor_encode_ctx     = cbor_encode_ctx;

    /* Get the key id because it goes into the headers that are about
     to be made. */
    return_value = get_keyid(cose_alg_id,key_select, kid_storage, &kid);
    if(return_value) {
        goto Done;
    }

    /* Get started with the tagged array that holds the four parts of
     a cose single signed message */
    QCBOREncode_AddTag(cbor_encode_ctx, COSE_SIGN1_TAG);
    QCBOREncode_OpenArray(cbor_encode_ctx);

    /* The protected headers, which are added as a wrapped bstr  */
    psa_outvec protected_header_storage_vec =
        USEFUL_VEC_FROM_BYTE_ARRAY(me->protected_headers_storage);
    me->protected_headers = make_protected_header(cose_alg_id,
                                                  protected_header_storage_vec);
    if(useful_vec_is_invec_null_or_empty(me->protected_headers)) {
        /* The sizing of storage for protected headers is
          off (should never happen in tested, released code) */
        return_value = T_COSE_ERR_PSA_SUCCESS;
        goto Done;
    }
    QCBOREncode_AddBytes(cbor_encode_ctx,
                         useful_vec_2_UsefulBufC(me->protected_headers));

    /* The Unprotected headers, there is only one, the kid */
    QCBOREncode_OpenMap(cbor_encode_ctx);
    QCBOREncode_AddBytesToMapN(cbor_encode_ctx,
                               COSE_HEADER_PARAM_KID,
                               useful_vec_2_UsefulBufC(kid));
    QCBOREncode_CloseMap(cbor_encode_ctx);

    /* Any failures in CBOR encoding will be caught in finish
     when the CBOR encoding is closed off. No need to track
     here as the CBOR encoder tracks it internally. */

    return_value = T_COSE_ERR_PSA_SUCCESS;

Done:
    return return_value;
}


/*
 See t_cose_sign1.h
 */
enum t_cose_err_t t_cose_sign1_finish(struct t_cose_sign1_ctx *me,
                                      psa_invec signed_payload)
{
    /* approximate stack use on 32-bit machine:
       4 + 8 + (64 + 8) + (GENERIC_HASH_SIZE_SHA256 + 8) = 124 bytes
       Inlined functions will increase stack use */

    enum t_cose_err_t          return_value;
    /* pointer and length of the completed tbs hash */
    psa_invec                  tbs_hash;
    /* Pointer and length of the completed signature */
    psa_invec                  signature;
    /* Buffer for the actual signature */
    USEFUL_VEC_MAKE_STACK_UV(  signature_storage,
                                   T_COSE_MAX_SIG_SIZE);
    /* Buffer for the tbs hash. Only big enough for SHA256 */
    USEFUL_VEC_MAKE_STACK_UV(  tbs_hash_storage,
                               PSA_HASH_SIZE(PSA_ALG_SHA_256));

    /* Create the hash of the to-be-signed bytes. Inputs to the hash
     are the protected headers, the payload that getting signed, the
     cose signature alg from which the hash alg is determined. The
     cose_algorithm_id was checked in t_cose_sign1_init() so it
     doesn't need to be checked here. */
    return_value = create_tbs_hash(tbs_hash_storage,
                                   me->cose_algorithm_id,
                                   &tbs_hash,
                                   me->protected_headers,
                                   signed_payload);
    if(return_value) {
        goto Done;
    }

    /* Compute the signature using public key crypto. The key selector
     and algorithm ID are passed in to know how and what to sign
     with. The hash of the TBS bytes are what is signed. A buffer in
     which to place the signature is passed in and the signature is
     returned.

     Short-circuit signing is invoked if requested. It does
     no public key operation and requires no key. It is
     just a test mode. */
    if(me->short_circuit_sign) {
        return_value = short_circuit_sign(me->cose_algorithm_id,
                                          tbs_hash,
                                          signature_storage,
                                          &signature);
    } else {
        return_value = public_key_sign(me->cose_algorithm_id,
                                       me->key_select,
                                       tbs_hash,
                                       signature_storage,
                                       &signature);
    }
    if(return_value) {
        goto Done;
    }

    /* Add signature to CBOR and close out the array */
    QCBOREncode_AddBytes(me->cbor_encode_ctx,
                         useful_vec_2_UsefulBufC(signature));
    QCBOREncode_CloseArray(me->cbor_encode_ctx);

    /* CBOR encoding errors are tracked in the CBOR encoding
     context and handled in the layer above this */

Done:
    return return_value;
}
