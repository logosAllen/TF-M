/*
 * useful_vec.h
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


#ifndef __USEFUL_VEC_H__
#define __USEFUL_VEC_H__

#include "UsefulBuf.h"
#include "psa_client.h"


/**
 \file TF-M coding style version of UsefulBuf

 This file is a renaming wrapper around UsefulBuf to be compatible
 with TF-M coding guidelines which does not allow camelCase naming. It
 adds no new functionality to UsefulBuf.

 The coding guidlines compatible name for "UsefulBuf" is "useful_vec".

 This only makes UsefulBuf, not UsefulOutBut and UsefulInBuf available
 with non camelCase naming as that is all that is needed.

 It uses psa_invec for UsefulBufC and psa_outvec for UsefulBuf as they
 are two types already defined for PSA that line up pretty close with
 the intent of UsefulBuf.

 It includes functions to convert between UsefulBuf types and PSA vec
 types.

 None of this adds any object code to the end executable as it all
 gets optimized out.

 Only new functions, the conversion functions are documented here as
 the rest documented in UsefulBuf.h.

 This code is not compatible with C++ because it uses compound
 literals, one of the things that is not compatible between C and C++.
 Thus there is no "extern C" definition.

 */



/**
 * \brief Convert a psa_invec to a UsefulBufC
 *
 * \param[in] in  psa_invec to convert
 *
 * \return The converted UsefulBufC
 *
 * This just does type conversion, not any
 * actual work, so it results in no object code
 * in the executable.
 */
static inline UsefulBufC useful_vec_2_UsefulBufC(psa_invec in)
{
    return (UsefulBufC){in.base, in.len};
}

/**
 * \brief Convert a psa_outvec to a UsefulBuf
 *
 * \param[in] out  psa_outvec to convert
 *
 * \return The converted UsefulBuf
 *
 * This just does type conversion, not any
 * actual work, so it results in no object code
 * in the executable.
 */
static inline UsefulBuf useful_vec_2_UsefulBuf(psa_outvec out)
{
    return (UsefulBuf){out.base, out.len};
}

/**
 * \brief Convert a UsefulBufC to a psa_invec
 *
 * \param[in] UBC  UsefulBufC to convert
 *
 * \return The converted psa_invec
 *
 * This just does type conversion, not any
 * actual work, so it results in no object code
 * in the executable.
 */
static inline psa_invec UsefulBufC_2_useful_vec(UsefulBufC UBC)
{
    return (psa_invec){UBC.ptr, UBC.len};
}


/* See UsefulBuf.h */
#define USEFUL_VEC_NULL_INVEC  ((psa_invec) {NULL, 0})
#define USEFUL_VEC_NULL_OUTVEC ((psa_outvec) {NULL, 0})

/* See UsefulBuf.h */
#define USEFUL_VEC_MAKE_STACK_UV(name, size) \
    uint8_t    __pBuf##name[(size)];\
    psa_outvec  name = {__pBuf##name , sizeof( __pBuf##name )}


/* See UsefulBuf.h */
#define USEFUL_VEC_FROM_BYTE_ARRAY_LITERAL(bytes) \
     ((psa_invec) {(bytes), sizeof(bytes)})


/* See UsefulBuf.h */
#define USEFUL_VEC_FROM_BYTE_ARRAY(bytes) \
    ((psa_outvec) {(bytes), sizeof(bytes)})


/* See UsefulBuf.h */
static inline int useful_vec_is_invec_null(psa_invec in)
{
    return !in.base;
}

/* See UsefulBuf.h */
static inline int useful_vec_is_invec_empty(psa_invec in)
{
    return !in.len;
}

/* See UsefulBuf.h */
static inline int useful_vec_is_invec_null_or_empty(psa_invec in)
{
    return useful_vec_is_invec_empty(in) || useful_vec_is_invec_null(in);
}

/* See UsefulBuf.h */
static inline psa_invec useful_vec_head(psa_invec in, size_t amount)
{
    return UsefulBufC_2_useful_vec(UsefulBuf_Head(useful_vec_2_UsefulBufC(in),
                                                  amount));
}

/* See UsefulBuf.h */
static inline psa_invec useful_vec_tail(psa_invec in, size_t amount)
{
    return UsefulBufC_2_useful_vec(UsefulBuf_Tail(useful_vec_2_UsefulBufC(in),
                                                  amount));
}

/* See UsefulBuf.h */
static inline int useful_vec_compare(psa_invec a1, psa_invec a2)
{
    return UsefulBuf_Compare(useful_vec_2_UsefulBufC(a1),
                             useful_vec_2_UsefulBufC(a2));
}

/* See UsefulBuf.h */
static inline psa_invec useful_vec_copy(psa_outvec dest, psa_invec src) {
    return UsefulBufC_2_useful_vec(
                UsefulBuf_Copy(useful_vec_2_UsefulBuf(dest),
                               useful_vec_2_UsefulBufC(src)));

}

#endif /* __USEFUL_VEC_H__ */
