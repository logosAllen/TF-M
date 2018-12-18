/*
 * token_main.h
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

#ifndef __TOKEN_MAIN_H__
#define __TOKEN_MAIN_H__

#include "psa_client.h"


enum attest_token_err_t {
    ATTEST_TOKEN_ERR_SUCCESS = 0,
    /** The buffer passed in to receive the token is too small */
    ATTEST_TOKEN_ERR_TOO_SMALL,
    /** Something went wrong formatting the CBOR, most likely the payload
     has maps or arrays that are not closed */
    ATTEST_TOKEN_ERR_CBOR_FORMATTING,
    /** A general, unspecific error when creating the token */
    ATTEST_TOKEN_ERR_GENERAL,
    /** A hash function that is needed to make the token is not available */
    ATTEST_TOKEN_ERR_HASH_UNAVAILABLE
};


/** The default key to sign tokens with for this device
 */
#define TOKEN_OPT_DEFAULT_KEY  0x00


/** Sign with the globally known debug key. This key is
 * always available. It is always the same on every device.
 * It is very useful for test and debug. Tokens signed
 * by it have no security value because they can be forged
 * because this debug key is considered to be widely known.
 */
#define TOKEN_OPT_DEBUG_KEY    0x07

/** Request that the claims internally generated not be added to the token.
 * This is a test mode that results in a static token that never changes.
 */
#define TOKEN_OPT_OMIT_CLAIMS        0x40000000


/** A special test mode where a proper signature is not produced. In its place
 * there is a concatenation of hashes of the payload to be the same size as the
 * signature. This works and can be used to verify all of the SW stack except
 * the public signature part. The token has no security value in this mode
 * because anyone can replicate it. */
#define TOKEN_OPT_SHORT_CIRCUIT_SIGN 0x80000000


/*
 * \brief Main entry point to create an attestation token
 *
 * \param[in] option_flags      Key select and other options
 * \param[in] nonce             Pointer and length of the nonce
 * \param[in] buffer            Pointer and length of buffer to
 *                              output the token into
 * \param[out] completed_token  Place to put pointer and length
 *                              of completed token
 *
 * \return various errors. See attest_token_err_t.
 *
 * This creates an EAT/CWT format token. This will gather up the
 * internal claims and format them into a payload. Then it will
 * sign the payload in the COSE Sign1 format.
 *
 * The key for signing is in some PSA key slot.
 */
enum attest_token_err_t token_main(psa_invec nonce,
                                   psa_outvec buffer,
                                   psa_invec *completed_token);


#endif /* __TOKEN_MAIN_H__ */
