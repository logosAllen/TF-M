/*
 * t_cose_sign1.h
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

#ifndef __T_COSE_SIGN1_H__
#define __T_COSE_SIGN1_H__

#include <stdint.h>
#include "qcbor.h"
#include "psa_client.h"  /* for psa_invec */


/* Private value. Intentionally not documented for Doxygen.
 * This is the space allocated for the encoded protected headers.  It
 * needs to be big enough for make_protected_header() to succeed. It
 * currently sized for one header with an algorithm ID up to 32 bits
 * long -- one byte for the wrapping map, one byte for the label, 5
 * bytes for the ID. If this is made accidentially too small, QCBOR will
 * only return an error, and not overrun any buffers.
 */
#define T_COSE_SIGN1_MAX_PROT_HEADER (1+1+5)


/**
 * This is the context for creating a COSE Sign1
 * structure. The caller should allocate it and
 * pass it to the functions here.
 * This is about 32 bytes.
 */
struct t_cose_sign1_ctx {
    /* Private data structure */
    uint8_t             protected_headers_storage[T_COSE_SIGN1_MAX_PROT_HEADER];
    psa_invec           protected_headers;
    int32_t             cose_algorithm_id;
    int32_t             key_select;
    bool                short_circuit_sign;
    QCBOREncodeContext *cbor_encode_ctx;
};


/* TODO: document this */
enum t_cose_err_t {
    T_COSE_ERR_PSA_SUCCESS = 0,
    T_COSE_ERR_UNKNOWN_SIGNING_ALG,
    T_COSE_ERR_PROTECTED_HEADERS,
    T_COSE_ERR_UNSUPPORTED_HASH,
    T_COSE_ERR_HASH_GENERAL_FAIL,
    T_COSE_ERR_HASH_BUFFER_SIZE,
    T_COSE_ERR_SIG_BUFFER_SIZE
};


/**
 * \brief  Initialize to start creating a COSE_Sign1.
 *
 * \param[in] me                   The cose signing context.
 * \param[in] short_circuit_sign   Select special test mode.
 * \param[in] cose_algorithm_id    The signing alg ID from COSE IANA registry.
 * \param[in] key_select           Which signing key to use.
 * \param[in] cbor_encode_ctx      The CBOR encoder context to output to.
 *
 * \return Error code (TODO: error codes)
 *
 * This COSE_Sign1 implementations is optimized for creating EAT tokens. It
 * should work for CWT and others use cases too. The main point of the
 * opmization is that only one output buffer is needed. There is no need
 * for one buffer to hold the payload and another to hold the end result
 * COSE Sign 1. The payload can be encoded right into its final place in
 * the end result COSE Sign 1.
 *
 * To use this, create a QCBOREncodeContext and initialize it with an
 * output buffer big enough to hold the payload and the COSE Sign 1
 * overhead. This overhead is about 30 bytes plus the size of the
 * signatue and the size of the key ID.
 *
 * After the QCBOREncodeContext is initialized, call t_cose_sign1_init()
 * on it.
 *
 * Next call QCBOREncode_BstrWrap() to indicate the start of the paylod.
 *
 * Next call various QCBOREncode_Addxxxx methods to create the payload.
 *
 * Next call QCBOREncode_CloseBstrWrap() to indicate the end of the
 * payload. This will also return a pointer and length of the payload
 * that gets hashed.
 *
 * Next call t_cose_sign1_finish() with the pointer and length of the
 * payload.  This will do all the cryptography and complete the COSE
 * Sign1.
 *
 * Finally, call QCBOREncode_Finish() to get the pointer and length of
 * the complete token.
 */
enum t_cose_err_t t_cose_sign1_init(struct t_cose_sign1_ctx *me,
                                    bool short_circuit_sign,
                                    int32_t cose_algorithm_id,
                                    int32_t key_select,
                                    QCBOREncodeContext *cbor_encode_ctx);


/**
 * \brief Finsih creation of the COSE_Sign1.
 *
 * \param[in] me       The cose signing context.
 * \param[in] payload  The pointer and length of the payload.
 *
 * \return One of the  T_COSE_ERR_XXX errors (TODO: detail the errors)
 *
 * This is when the signature algorithm is run.  The payload is
 * used only to compute the hash for signing. The completed COSE_Sign1
 * is retrieved from the cbor_encode_ctx by calling QCBOREncode_Finish()
 */
enum t_cose_err_t t_cose_sign1_finish(struct t_cose_sign1_ctx *me,
                                      psa_invec payload);


#endif /* __T_COSE_SIGN1_H__ */
