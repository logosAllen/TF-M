/*
 * token_main.c
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */


#include "token_main.h"
#include "attest_token.h"
#include "t_cose_defines.h"
#include "useful_buf.h"
#include "eat_attest_defines.h"


/*
 This does the CBOR formatting for a measurement claim
 */
static void add_a_measurement(QCBOREncodeContext *cbor_encode_ctx,
                              struct useful_buf_c component_hash)
{
    QCBOREncode_OpenMapInMapN(cbor_encode_ctx, EAT_CBOR_LABEL_MEASUREMENT);
    QCBOREncode_AddBytesToMapN(cbor_encode_ctx,
                               EAT_CBOR_LABEL_MEASUREMENT_VALUE,
                               component_hash);
    QCBOREncode_CloseMap(cbor_encode_ctx);
}


/*
 This does the CBOR formatting for an individual SW component cliam
 */
static void
add_a_sw_component(QCBOREncodeContext *cbor_encode_ctx,
                   const char *component_name,
                   struct useful_buf_c component_hash,
                   struct useful_buf_c component_version)
{
    QCBOREncode_OpenMap(cbor_encode_ctx);
    QCBOREncode_AddSZStringToMapN(cbor_encode_ctx,
                                  EAT_CBOR_LABEL_SW_NAME,
                                  component_name);
    QCBOREncode_AddBytesToMapN(cbor_encode_ctx,
                               EAT_CBOR_LABEL_VERSION,
                               component_version);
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
                       (struct useful_buf_c){"hashhashhash", 12},
                       (struct useful_buf_c){(uint8_t []){0x01,0x02,0x03}, 3});

    add_a_sw_component(cbor_encode_ctx,
                       "Component 2",
                       (struct useful_buf_c){"mashmashmash", 12},
                       (struct useful_buf_c){(uint8_t []){0xf3,0xf2,0xf3}, 3});

    QCBOREncode_CloseArray(cbor_encode_ctx);

    return 0; /* TODO: correct error */
}


/*
 Main entry point to create a token.
 */
enum attest_token_err_t token_main(struct useful_buf_c nonce,
                                   struct useful_buf buffer,
                                   struct useful_buf_c *completed_token)
{
    enum attest_token_err_t return_value;
    struct attest_token_ctx attest_token_ctx;
    int                     key_select;
    int                     alg_select;
    uint32_t                option_flags;
    struct useful_buf_c               nonce2;

    if(nonce.len == 36) {
        /* Special nonce with option flags appended. This can be removed when
           the public API can take option_flags. This hinges on 36 byte nonces
           not being used. This could also be accomplished with a special nonce
           value, which would have a 1 in 2**256 probability of collision. */
        nonce2 = useful_buf_head(nonce, 32);
        option_flags = *(uint32_t *)((uint8_t *)nonce.ptr + 32);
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

