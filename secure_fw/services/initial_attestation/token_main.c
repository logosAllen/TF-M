/*
 token_main.c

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


#include "token_main.h"
#include "attest_token.h"
#include "t_cose_defines.h"

enum attest_token_err_t token_main(uint32_t option_flags, psa_invec nonce, psa_outvec buffer, psa_invec *completed_token)
{
    enum attest_token_err_t return_value;
    struct attest_token_ctx attest_token_ctx;
    int                     key_select;
    int                     alg_select;

    key_select = option_flags & 0x7; /* Lower three bits are the key select */

    /* --- Map the key select an algorithm. Maybe someday we'll support something other than ES256 --- */
    switch(key_select) {
        default:
            alg_select = COSE_ALG_ES256;
    }

    /* --- Get started creating the token --- */
    return_value = attest_token_start(&attest_token_ctx, option_flags, key_select, alg_select, buffer);
    if(return_value) {
        goto Done;
    }

    /* --- Add the Claims --- */
    attest_token_add_bstr(&attest_token_ctx, CBOR_TOKEN_NONCE_LABEL, nonce);

    if(!(option_flags & TOKEN_OPT_OMIT_CLAIMS)) {
        /* Add the other claims... */

        // TODO: add the other claims here
    }

    /* --- Finish up creating the token --- */
    return_value = attest_token_finish(&attest_token_ctx, completed_token);
    if(return_value) {
        goto Done;
    }

Done:
    return return_value;
}

