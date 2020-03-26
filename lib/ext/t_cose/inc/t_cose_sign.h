/*
 * t_cose_sign.h
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __T_COSE_SIGN_H__
#define __T_COSE_SIGN_H__

#include <stdint.h>

#include "qcbor.h"
#include "t_cose_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * This selects a signing test mode called _short_ _circuit_
 * _signing_. This mode is useful when there is no signing key
 * available, perhaps because it has not been provisioned or
 * configured for the particular device. It may also be because the
 * public key cryptographic functions have not been connected up in
 * the cryptographic adaptation layer.
 *
 * It has no value for security at all. Data signed this way MUST NOT
 * be trusted as anyone can sign like this.
 *
 * In this mode, the signature is the hash of that which would
 * normally be signed by the public key algorithm. To make the
 * signature the correct size for the particular algorithm, instances
 * of the hash are concatenated to pad it out.
 *
 * This mode is very useful for testing because all the code except
 * the actual signing algorithm is run exactly as it would if a proper
 * signing algorithm was run. This can be used for end-end system
 * testing all the way to a server or relying party, not just for
 * testing device code as t_cose_sign1_verify() supports it too.
 */
#define T_COSE_OPT_SHORT_CIRCUIT_SIG 0x00000001


/**
 * An \c option_flag for t_cose_sign1_sign_init() to not add the CBOR
 * type 6 tag for \c COSE_Sign1 whose value is 18. Some uses of COSE
 * may require this tag be absent because it is known that it is a \c
 * COSE_Sign1 from surrounding context.
 *
 * Or said another way, per the COSE RFC, this code produces a \c
 * COSE_Sign1_Tagged by default and a \c COSE_Sign1 when this flag is
 * set.  The only difference between these two is the CBOR tag.
 */
#define T_COSE_OPT_OMIT_CBOR_TAG 0x00000002


/**
 * This selects a test mode called _short_ _circuit_
 * _tagging_. This mode is useful when the symmetric key is unavailable
 * or unable to be accessed, perhaps because it has not been provisioned or
 * configured for the particular device.
 *
 * It has no value for security at all. Data signed this way MUST NOT
 * be trusted as anyone can sign like this.
 *
 * In this mode, the tag is the hash of that which would normally be MACed by
 * a symmetric key.
 *
 * This mode is very useful for testing because all the code except
 * the actual MAC algorithm is run exactly as it would if a proper
 * MAC algorithm was run. This can be used for end-end system
 * testing all the way to a server or relying party, not just for
 * testing device code as t_cose_mac0_verify() supports it too.
 */
#define T_COSE_OPT_SHORT_CIRCUIT_TAG 0x00000004


/**
 * This is the context for creating a COSE structure. The
 * caller should allocate it and pass it to the functions here.  This
 * is about 100 bytes so it fits easily on the stack.
 */
struct t_cose_sign_ctx {
    enum t_cose_type_t    msg_type;
    /* Private data structure */
    uint8_t               protected_parameters_buffer[T_COSE_SIGN_MAX_SIZE_PROTECTED_PARAMETERS];
    struct q_useful_buf_c protected_parameters; /* The encoded protected parameters */
    int32_t               cose_algorithm_id;
    struct t_cose_key     signing_key;
    int32_t               option_flags;
    struct q_useful_buf_c kid;
#ifndef T_COSE_DISABLE_CONTENT_TYPE
    uint32_t              content_type_uint;
    const char *          content_type_tstr;
#endif
};

#ifdef __cplusplus
}
#endif


#endif /* __T_COSE_SIGN_H__ */
