/*
 * token_main.c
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


#include "token_main.h"
#include "attest_token.h"
#include "t_cose_defines.h"
#include "useful_vec.h"
#include "eat_attest_defines.h"


/*
 This does the CBOR formatting for a measurement claim
 */
static void add_a_measurement(QCBOREncodeContext *cbor_encode_ctx,
                              psa_invec component_hash)
{
    QCBOREncode_OpenMapInMapN(cbor_encode_ctx, EAT_CBOR_LABEL_MEASUREMENT);
    QCBOREncode_AddBytesToMapN(cbor_encode_ctx,
                               EAT_CBOR_LABEL_MEASUREMENT_VALUE,
                               useful_vec_2_UsefulBufC(component_hash));
    QCBOREncode_CloseMap(cbor_encode_ctx);
}


/*
 This does the CBOR formatting for an individual SW component cliam
 */
static void add_a_sw_component(QCBOREncodeContext *cbor_encode_ctx,
                                           const char *component_name,
                                           psa_invec component_hash,
                                           psa_invec component_version)
{
    QCBOREncode_OpenMap(cbor_encode_ctx);
    QCBOREncode_AddSZStringToMapN(cbor_encode_ctx,
                                  EAT_CBOR_LABEL_SW_NAME,
                                  component_name);
    QCBOREncode_AddBytesToMapN(cbor_encode_ctx,
                               EAT_CBOR_LABEL_VERSION,
                               useful_vec_2_UsefulBufC(component_version));
    add_a_measurement(cbor_encode_ctx, component_hash);
    QCBOREncode_CloseMap(cbor_encode_ctx);
}


/*
 Fetches the information for all SW components and adds claims for them
 */
enum attest_token_err_t add_sw_components(QCBOREncodeContext *cbor_encode_ctx)
{
    QCBOREncode_OpenArrayInMapN(cbor_encode_ctx, EAT_CBOR_LABEL_SW_COMPONENTS);

    // Lots TODO: fetch the real stuff for SW components, more SW components
    add_a_sw_component(cbor_encode_ctx,
                       "Component 1",
                       (psa_invec){"hashhashhash", 12},
                       (psa_invec){(uint8_t []){0x01, 0x02, 0x03}, 3});

    add_a_sw_component(cbor_encode_ctx,
                       "Component 2",
                       (psa_invec){"mashmashmash", 12},
                       (psa_invec){(uint8_t []){0xf3, 0xf2, 0xf3}, 3});

    QCBOREncode_CloseArray(cbor_encode_ctx);

    return 0; /* TODO: correct error */
}


/*
 Main entry point to create a token.
 */
enum attest_token_err_t token_main(psa_invec nonce,
                                   psa_outvec buffer,
                                   psa_invec *completed_token)
{
    enum attest_token_err_t return_value;
    struct attest_token_ctx attest_token_ctx;
    int                     key_select;
    int                     alg_select;
    uint32_t                option_flags;
    psa_invec               nonce2;

    if(nonce.len == 36) {
        /* Special nonce with option flags appended. This can be removed when
           the public API can take option_flags. This hinges on 36 byte nonces
           not being used. This could also be accomplished with a special nonce
           value, which would have a 1 in 2**256 probability of collision. */
        nonce2 = useful_vec_head(nonce, 32);
        option_flags = *(uint32_t *)((uint8_t *)nonce.base + 32);
    } else {
        nonce2 = nonce;
        option_flags = 0;
    }

    key_select = option_flags & 0x7; /* Lower three bits are the key select */

    /* Map the key select to an algorithm. Maybe someday we'll support something
     other than ES256 */
    switch(key_select) {
    default:
        alg_select = COSE_ALG_ES256;
    }

    /* Get started creating the token. This sets up the CBOR and COSE contexts
     which causes the COSE headers to be constructed. */
    return_value = attest_token_start(&attest_token_ctx,
                                      option_flags,
                                      key_select,
                                      alg_select,
                                      buffer);
    if(return_value) {
        goto Done;
    }

    /* From here up to the call to attest_token_finish() is where
     all the claims are added to the payload. For the most part
     this is just calling all the CBOR encoding functions to
     output the payload. */
    attest_token_add_bstr(&attest_token_ctx, EAT_CBOR_LABEL_NONCE, nonce2);

    if(!(option_flags & TOKEN_OPT_OMIT_CLAIMS)) {
        QCBOREncodeContext *cbor_encode_ctx =
            attest_token_borrow_cbor_cntxt(&attest_token_ctx);

        add_sw_components(cbor_encode_ctx);

        /* Add other claims that are not the nonce */
    }

    /* Finish up creating the token. This is where the actual signature
     is generated. This finishes up the CBOR encoding too. */
    return_value = attest_token_finish(&attest_token_ctx, completed_token);

Done:
    return return_value;
}

