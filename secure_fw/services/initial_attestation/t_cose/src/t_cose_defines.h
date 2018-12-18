/*
 t_cose_defines.h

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

#ifndef t_cose_defines_h
#define t_cose_defines_h

/*
 These are defined in the COSE standard, RFC 8152, or in the IANA
 registry for COSE at https://www.iana.org/assignments/cose/cose.xhtml
 */



/* COSE Header parameters: https://www.iana.org/assignments/cose/cose.xhtml#header-parameters */

/* Cryptographic algorithm to use */
#define COSE_HEADER_PARAM_ALG 1

/* The Key ID header */
#define COSE_HEADER_PARAM_KID 4


/* COSE Algorithms: https://www.iana.org/assignments/cose/cose.xhtml#algorithms */

/* ECDSA w/ SHA-256 */
#define COSE_ALG_ES256 -7


/* From RFC 8152, section 4.4 */
#define COSE_SIG_CONTEXT_STRING_SIGNATURE1 "Signature1"


/* COSE registry doesn't define an ID for a pure hash function
   We need one for internal use, so this is defined.
 */
#define COSE_ALG_SHA256_PROPRIETARY -72000


/* From CBOR IANA registry, https://www.iana.org/assignments/cbor-tags/cbor-tags.xhtml */
#define COSE_SIGN1_TAG 18

#define COSE_KEY_TYPE_EC2       2

#define COSE_ELLIPTIC_CURVE_P_256 1


#define COSE_KEY_KTY            1
#define COSE_KEY_CRV           -1
#define COSE_KEY_X_COORDINATE  -2
#define COSE_KEY_Y_COORDINATE  -3


/* Compile time constant for largest signature that can be handled.
 Set at 64 bytes for ECDSA 256
 */
#define MAX_SIG_SIZE 64


static inline size_t signature_size(int32_t cose_signature_algorithm)
{
    switch(cose_signature_algorithm) {
        case COSE_ALG_ES256:
            return 64; /* Size of an ECDSA 256 signature */
        default:
            return MAX_SIG_SIZE;
    }
}


#endif /* t_cose_defines_h */
