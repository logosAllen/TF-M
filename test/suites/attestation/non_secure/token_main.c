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
#include "t_cose_defines.h"
#include "useful_buf.h"
#include "attest_eat_defines.h"


/**
 * \file token_main.c
 *
 * \brief Example code and test driver for creating a token.
 */


/*
 * Public function. See t_cose_sign1_sign.h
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
    struct useful_buf_c     nonce2;

    if(nonce.len == 36) {
        /* Special nonce with option flags appended. This can be
         *  removed when the public API can take option_flags. This
         *  hinges on 36 byte nonces not being used. This could also
         *  be accomplished with a special nonce value, which would
         *  have a 1 in 2**256 probability of collision. */
        nonce2 = useful_buf_head(nonce, 32);
        option_flags = *(uint32_t *)((uint8_t *)nonce.ptr + 32);
    } else {
        nonce2 = nonce;
        option_flags = 0;
    }

    /* Lower three bits are the key select */
    key_select = option_flags & 0x7;


    /* Map the key select to an algorithm. Maybe someday we'll support
     * something other than ES256 */
    switch(key_select) {
    default:
        alg_select = COSE_ALGORITHM_ES256;
    }

    /* Get started creating the token. This sets up the CBOR and COSE
     * contexts which causes the COSE headers to be constructed. */
    return_value = attest_token_start(&attest_token_ctx,
                                      option_flags,
                                      key_select,
                                      alg_select,
                                      buffer);
    if(return_value) {
        goto Done;
    }

    /* From here up to the call to attest_token_finish() is where all
     * the claims are added to the payload. For the most part this is
     * just calling all the CBOR encoding functions to output the
     * payload. */
    attest_token_add_bstr(&attest_token_ctx, EAT_CBOR_ARM_LABEL_NONCE, nonce2);

    if(!(option_flags & TOKEN_OPT_OMIT_CLAIMS)) {
        /* These claims are just fake for testing */
        attest_token_add_integer(&attest_token_ctx,
                                 EAT_CBOR_ARM_LABEL_CLIENT_ID,
                                 54321);

        attest_token_add_tstr(&attest_token_ctx,
                              EAT_CBOR_ARM_LABEL_HW_VERSION,
                              USEFUL_BUF_FROM_SZ_LITERAL("1.2.4.8"));
    }

    /* Finish up creating the token. This is where the actual
     * signature is generated. This finishes up the CBOR encoding
     * too. */
    return_value = attest_token_finish(&attest_token_ctx, completed_token);

Done:
    return return_value;
}

