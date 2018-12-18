/*
 attest_token.h

 Copyright 2018, Laurence Lundblade

 Redistribution and use in source and binary forms, with or without modification,
 are permitted provided that the following conditions are met:

 1. Redistributions of source code must retain the above copyright notice, this
 list of conditions and the following disclaimer.

 2. Redistributions in binary form must reproduce the above copyright notice, this
 list of conditions and the following disclaimer in the documentation and/or other
 materials provided with the distribution.

 3. Neither the name of the copyright holder nor the names of its contributors may
 be used to endorse or promote products derived from this software without specific
 prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
 INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
 OF SUCH DAMAGE.
 */


#ifndef ATTEST_TOKEN_h
#define ATTEST_TOKEN_h


#include <stdint.h>
#include "UsefulBuf.h"
#include "qcbor.h"
#include "psa_client.h"
#include "t_cose_sign1.h"


#define CBOR_TOKEN_NONCE_LABEL 44 /* TODO: fill in with the real one when it is known */

/*
 This is roughly 148 bytes + 32 bytes = 180 bytes
 */
struct attest_token_ctx {
    QCBOREncodeContext      cbor_enc_ctx;
    uint32_t                opt_flags;
    int32_t                 key_select;
    struct t_cose_sign1_ctx signer_ctx;
};

/**
  Attestation Token Creation

 This layer drives the COSE sign 1 implementaiton to create an
 EAT token.

 It owns a QCBOREncode context. That context is given to
 the COSE sign 1 object. It can also be "borrowed" by
 users of this object for more efficient construction of
 the COSE signed payload.
 */


/**
 @brief Initalize a token creation context.

 @param[in] me  The token creation context to be initialized
 @param[in] opt_flags Flags to select different custom options
 @param[in] key_select Selects which attestation key to sign with
 @param[in] alg_select Ciphersuite-like designator signing and hash algorithn to use
 @param[out] out_buffer The output buffer to write the encoded token into

 The size of the buffer in pOut (pOut->len) determines the size of the token that can
 be created. It must be able to hold the final encoded and signed token. The data
 encoding overhead is just that of CBOR. The signing overhead depends on the
 signing key size. It is about 150 bytes for ATTEST_TOKEN_CIPHERSUITE_256.

 */
enum attest_token_err_t attest_token_start(struct attest_token_ctx *me,
                                           uint32_t opt_flags,
                                           int32_t key_select,
                                           int32_t alg_select,
                                           psa_outvec out_buffer);


/*
 The following methods are called to add claims to the
 token.

 The nonce should always be added.

 The core, basic claims like OEM ID and UEID will
 be added automatically.

 There are generic methods for adding custom
 and new claims to the token.

 Some are inline functions or macros that result
 in no object code if they are not used. Others
 may be dead-stripped by the linker if they are not
 used.
 */


/*
 Allows the caller to encode CBOR right into
 the output buffer using any of the QCBOREncode_AddXXXX()
 methods.

 */
QCBOREncodeContext *attest_token_borrow_cbor_context(struct attest_token_ctx *me);


/**
 @brief Add a 64-bit signed integer claim

 @param[in] me Token Creation Context
 @param[in] label integer label for claim
 @param[in] value The integer claim data
 */
void attest_token_add_integer(struct attest_token_ctx *me, int32_t label, int64_t value);


/**
 @brief Add a binary string claim

 @param[in] me Token Creation Context
 @param[in] label integer label for claim
 @param[in] value The binary claim data
 */
void attest_token_add_bstr(struct attest_token_ctx *me, int32_t label, psa_invec value);


/**
 @brief Add a text string claim

 @param[in] me Token Creation Context
 @param[in] label integer label for claim
 @param[in] value The binary claim data
 */
void attest_token_add_tstr(struct attest_token_ctx *me, int32_t label, psa_invec value);


/**
 @brief Add some already-encoded CBOR to payload

 @param[in] me Token Creation Context
 @param[in] label integer label for claim
 @param[in] encoded The integer claim data

 Encoded CBOR must be a full map or full array
 or a non-aggregate type. It cannot be a partial
 map or array. It can be nested maps and
 arrays, but they must all be complete.
 */
void attest_token_add_encoded(struct attest_token_ctx *me, int32_t label, psa_invec encoded);


/**
 @brief Finish the token, complete the signing and get the result

 @param[in] me Token Creation Context
 @param[out] completed_token Pointer and length to completed token.

 @return One of the ATTEST_TOKEN_ERR_XXXX codes

 This completes the token after the payload has been added. When
 this is called the signing algorithm is run and the final formatting
 of the token is completed.
 */
enum attest_token_err_t attest_token_finish(struct attest_token_ctx *me, psa_invec *completed_token);



#endif /* ATTEST_TOKEN_h */
