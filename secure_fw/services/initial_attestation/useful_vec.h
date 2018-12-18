/*
 useful_vec.h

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


#ifndef useful_vec_h
#define useful_vec_h

#include "UsefulBuf.h"
#include "psa_client.h"



/**
 A "NULL" UsefulBufC is one that has no value in the same way a NULL pointer has no value.
 A UsefulBuf is NULL when the ptr field is NULL. It doesn't matter what len is.
 See UsefulBuf_IsEmpty() for the distinction between NULL and empty.
 */
#define USEFUL_VEC_NULL_INVEC  ((psa_invec) {NULL, 0})

/** A NULL UsefulBuf is one that has no memory associated the say way
 NULL points to nothing. It does not matter what len is.
 */
#define USEFUL_VEC_NULL_OUTVEC   ((psa_outvec) {NULL, 0})


static inline UsefulBufC useful_vec_2_UsefulBufC(psa_invec in) {
    return (UsefulBufC){in.base, in.len};
}

static inline UsefulBuf useful_vec_2_UsefulBuf(psa_outvec out) {
    return (UsefulBuf){out.base, out.len};
}

static inline psa_invec UsefulBufC_2_useful_vec(UsefulBufC UB) {
    return (psa_invec){UB.ptr, UB.len};
}


/**
 Make an automatic variable with name of type UsefulBuf and point it to a stack
 variable of the give size
 */
#define USEFUL_VEC_MAKE_STACK_UV(name, size) \
    uint8_t    __pBuf##name[(size)];\
    psa_outvec  name = {__pBuf##name , sizeof( __pBuf##name )}


/**
 Convert a literal byte array to a UsefulBufC.

 pBytes must be a literal string that you can take sizeof.
 It will not work on  non-literal arrays.

 */
#define USEFUL_VEC_FROM_BYTE_ARRAY_LITERAL(bytes) \
     ((psa_invec) {(bytes), sizeof(bytes)})


/**
 Make a byte array in to a UsefulBuf
 */
#define USEFUL_VEC_FROM_BYTE_ARRAY(bytes) \
    ((psa_outvec) {(bytes), sizeof(bytes)})


static inline int useful_vec_is_invec_null(psa_invec in) {
    return !in.base;
}

static inline int useful_vec_is_invec_empty(psa_invec in) {
    return !in.len;
}



static inline int useful_vec_is_invec_null_or_empty(psa_invec in) {
    return useful_vec_is_invec_empty(in) || useful_vec_is_invec_null(in);
}


static inline psa_invec useful_vec_head(psa_invec in, size_t amount) {
    /* This doesn't result in any extra code generation. It is just
     type conversion between identical types with different names */
    return UsefulBufC_2_useful_vec(UsefulBuf_Head(useful_vec_2_UsefulBufC(in), amount));
}


static inline psa_invec useful_vec_tail(psa_invec in, size_t amount) {
    /* This doesn't result in any extra code generation. It is just
     type conversion between identical types with different names */
    return UsefulBufC_2_useful_vec(UsefulBuf_Tail(useful_vec_2_UsefulBufC(in), amount));
}

static inline int useful_vec_compare(psa_invec a1, psa_invec a2) {
    return UsefulBuf_Compare(useful_vec_2_UsefulBufC(a1), useful_vec_2_UsefulBufC(a2));
}



#endif /* useful_vec_h */
