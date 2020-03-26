/*
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 * Copyright (c) 2020 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __T_COSE_MAC0_H_
#define __T_COSE_MAC0_H_

#include <stdint.h>
#include "qcbor.h"
#include "t_cose_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Format of to-be-maced bytes
 * This is defined in COSE (RFC 8152). It is the input to the HMAC operation.
 *
 * MAC_structure = [
 *      context : "MAC0",
 *      protected : empty_or_serialized_map,
 *      external_aad : bstr,
 *      payload : bstr
 * ]
 */
/**
 * This is the size of the first part of the CBOR encoded ToBeMaced
 * bytes. It is around 30 bytes.
 */
#define T_COSE_SIZE_OF_TBM \
    1 + /* For opening the array */ \
    sizeof(COSE_MAC_CONTEXT_STRING_MAC0) + /* "MAC0" */ \
    2 + /* Overhead for encoding string */ \
    T_COSE_MAC0_MAX_SIZE_PROTECTED_PARAMETERS + /* entire protected headers */ \
    1 + /* Empty bstr for absent external_aad */ \
    9 /* The max CBOR length encoding for start of payload */

/**
 * This is the context for creating a \c COSE_Mac0 structure. The caller
 * should allocate it and pass it to the functions here.  This is
 * about 32 bytes so it fits easily on the stack.
 */
struct t_cose_mac0_sign_ctx {
    /* Private data structure */
    uint8_t               protected_parameters_buffer[
                                    T_COSE_MAC0_MAX_SIZE_PROTECTED_PARAMETERS];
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

/**
 * Context for tag verification.  It is about 24 bytes on a
 * 64-bit machine and 12 bytes on a 32-bit machine.
 */
struct t_cose_mac0_verify_ctx {
    /* Private data structure */
    struct t_cose_key     verify_key;
    int32_t               option_flags;
};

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
#define T_COSE_OPT_SHORT_CIRCUIT_TAG 0x00000001

/**
 * \brief  Initialize to start creating a \c COSE_Mac0.
 *
 * \param[in] me                 The t_cose signing context.
 * \param[in] cose_algorithm_id  The algorithm of MAC. The IDs are
 *                               defined in [COSE (RFC 8152)]
 *                               (https://tools.ietf.org/html/rfc8152) or
 *                               in the [IANA COSE Registry]
 *                           (https://www.iana.org/assignments/cose/cose.xhtml).
 * \param[in] key_select         Which signing key to use.
 * \param[in] cbor_encode_ctx    The CBOR encoder context to output to.
 *
 * \return This returns one of the error codes defined by \ref t_cose_err_t.
 *
 * It is possible to use this to compute the exact size of the
 * resulting token so the exact sized buffer can be allocated. To do
 * this initialize the \c cbor_encode_ctx with \c UsefulBufC that has
 * a \c NULL pointer and large length like \c UINT32_MAX. Then run the
 * normal token creation.  The result will have a NULL pointer and the
 * length of the token that would have been created. When this is run
 * like this, the cryptographic functions will not actually run, but
 * the size of their output will be taken into account.
 *
 * So far, only HMAC is supported for \c COSE_Mac0 structure.
 *
 * To use this, create a \c QCBOREncodeContext and initialize it with
 * an output buffer big enough to hold the payload and the COSE Mac0
 * overhead. This overhead is about 30 bytes plus the size of the
 * tag and the size of the key ID.
 *
 * After the \c QCBOREncodeContext is initialized, call
 * t_cose_mac0_init() on it.
 *
 * Next call \c QCBOREncode_BstrWrap() to indicate the start of the
 * payload.
 *
 * Next call various \c QCBOREncode_Addxxxx() methods to create the
 * payload.
 *
 * Next call \c QCBOREncode_CloseBstrWrap() to indicate the end of the
 * payload. This will also return a pointer and length of the payload
 * that gets hashed.
 *
 * Next call t_cose_mac0_finish() with the pointer and length of the
 * payload.  This will do all the cryptography and complete the COSE
 * Mac0.
 *
 * Finally, call \c QCBOREncode_Finish() to get the pointer and length
 * of the complete token.
 */
static void
t_cose_mac0_sign_init(struct t_cose_mac0_sign_ctx *me,
                      int32_t                     option_flags,
                      int32_t                     cose_algorithm_id);

/**
 * \brief  Set the key and kid (key ID) for signing.
 *
 * \param[in] context      The t_cose signing context.
 * \param[in] signing_key  The signing key to use or \ref T_COSE_NULL_KEY.
 * \param[in] kid          COSE kid (key ID) parameter or \c NULL_Q_USEFUL_BUF_C.
 *
 * This needs to be called to set the signing key to use. The \c kid
 * may be omitted by giving \c NULL_Q_USEFUL_BUF_C.
 */
static void t_cose_mac0_set_signing_key(struct t_cose_mac0_sign_ctx *context,
                                        struct t_cose_key           signing_key,
                                        struct q_useful_buf_c       kid);

/**
 * \brief  Output first part and parameters for a \c COSE_Mac0 message.
 *
 * \param[in] context          The t_cose signing context.
 * \param[in] cbor_encode_ctx  Encoding context to output to.
 *
 * t_cose_mac0_sign_init() and t_cose_mac0_set_signing_key() must be
 * called before calling this.
 *
 * When this is called, the opening parts of the \c COSE_Mac0 message
 * are output to the \c cbor_encode_ctx.
 *
 * After this is called, the CBOR-formatted payload must be written to
 * the \c cbor_encode_ctx by calling all the various
 * \c QCBOREncode_AddXxx calls. It can be as simple or complex as needed.
 *
 * To complete the \c COSE_Mac0 call t_cose_mac0_encode_tag().
 *
 * The \c cbor_encode_ctx must have been initialized with an output
 * buffer to hold the \c COSE_Mac0 header parameters, the payload and the
 * tag.
 *
 * This and t_cose_mac0_encode_tag() can be used to calculate
 * the size of the \c COSE_Mac0 in the way \c QCBOREncode is usually
 * used to calculate sizes. In this case the \c t_cose_mac0_sign_ctx must
 * be initialized with the options, algorithm, key and kid just as
 * normal as these are needed to calculate the size. Then set up the
 * QCBOR encoder context with a \c NULL pointer and large length like
 * \c UINT32_MAX.  Call t_cose_mac0_encode_parameters(), then format
 * the payload into the encoder context, then call
 * t_cose_mac0_encode_tag().  Finally call \c
 * QCBOREncode_FinishGetSize() to get the length.
 */
enum t_cose_err_t
t_cose_mac0_encode_parameters(struct t_cose_mac0_sign_ctx *context,
                              QCBOREncodeContext          *cbor_encode_ctx);

/**
 * \brief Finish a \c COSE_Mac0 message by outputting the tag.
 *
 * \param[in] context          The t_cose signing context.
 * \param[in] cbor_encode_ctx  Encoding context to output to.
 *
 * \return This returns one of the error codes defined by \ref t_cose_err_t.
 *
 * Call this to complete creation of a tagged \c COSE_Mac0 started
 * with t_cose_mac0_encode_parameters().
 *
 * This is when the cryptographic MAC algorithm is run.
 *
 * The completed \c COSE_Mac0 message is retrieved from the
 * \c cbor_encode_ctx by calling \c QCBOREncode_Finish().
 */
enum t_cose_err_t
t_cose_mac0_encode_tag(struct t_cose_mac0_sign_ctx *context,
                       QCBOREncodeContext          *cbor_encode_ctx);

/**
 * \brief Initialize for \c COSE_Mac0 message verification.
 *
 * \param[in,out]  context       The context to initialize.
 * \param[in]      option_flags  Options controlling the verification.
 *
 * This must be called before using the verification context.
 */
static void
t_cose_mac0_verify_init(struct t_cose_mac0_verify_ctx *context,
                        int32_t                       option_flags);


/**
 * \brief Set key for \c COSE_Mac0 message verification.
 *
 * \param[in,out] context      The context of COSE_Mac0 verification
 * \param[in] verify_key       The verification key to use.
 *
 * Look up by kid parameter and fetch the key for MAC verification.
 * Setup the \ref verify_key structure and fill it in \ref context.
 */
static void
t_cose_mac0_set_verify_key(struct t_cose_mac0_verify_ctx *context,
                           struct t_cose_key             verify_key);

/**
 * \brief Verify a COSE_Mac0
 *
 * \param[in] context      The context of COSE_Mac0 verification
 * \param[in] cose_mac0    Pointer and length of CBOR encoded \c COSE_Mac0
 *                         that is to be verified.
 * \param[out] payload     Pointer and length of the still CBOR encoded
 *                         payload
 *
 * \return This returns one of the error codes defined by \ref t_cose_err_t.
 *
 * Verification involves the following steps.
 *
 * The CBOR structure is parsed and verified. It makes sure \c cose_mac0
 * is valid CBOR and that it is tagged as a \c COSE_Mac0.
 *
 * The signing algorithm is pulled out of the protected headers.
 *
 * The kid (key ID) is parsed out of the unprotected headers.
 * The verification key is obtained from unprotected headers in build
 * type Build.
 *
 * The payload is identified. It doesn't have to be parsed in detail
 * because it is wrapped in a bstr.
 *
 * Finally, the MAC verification is performed. The MAC algorithm to
 * use comes from the signing algorithm in the protected headers.
 * If the algorithm is not known or not supported this will error out.
 *
 * If it is successful, the pointer of the CBOR-encoded payload is
 * returned.
 */
enum t_cose_err_t t_cose_mac0_verify(struct t_cose_mac0_verify_ctx *context,
                                     struct q_useful_buf_c         cose_mac0,
                                     struct q_useful_buf_c         *payload,
                                     struct t_cose_parameters      *parameters);

#ifndef T_COSE_DISABLE_CONTENT_TYPE
/**
 * \brief Set the payload content type using CoAP content types.
 *
 * \param[in] context      The t_cose signing context.
 * \param[in] content_type The content type of the payload as defined
 *                         in the IANA CoAP Content-Formats registry.
 *
 * It is not allowed to have both a CoAP and MIME content type. This
 * error will show up when t_cose_mac0_encode_parameters() is called
 * as no error is returned by this function.
 *
 * The IANA CoAP Content-Formats registry is found
 * [here](https://www.iana.org/assignments/core-parameters/core-parameters.xhtml#content-formats).
 */
static inline void
t_cose_mac0_set_content_type_uint(struct t_cose_mac0_sign_ctx *context,
                                  uint16_t                    content_type);

/**
 * \brief Set the payload content type using MIME content types.
 *
 * \param[in] context      The t_cose signing context.
 * \param[in] content_type The content type of the payload as defined
 *                         in the IANA Media Types registry.

 *
 * It is not allowed to have both a CoAP and MIME content type. This
 * error will show up when t_cose_mac0_encode_parameters() is called.
 *
 * The IANA Media Types registry can be found
 * [here](https://www.iana.org/assignments/media-types/media-types.xhtml).
 * These have been known as MIME types in the past.
 */
static inline void
t_cose_mac0_set_content_type_tstr(struct t_cose_mac0_sign_ctx *context,
                                  const char                  *content_type);
#endif /* T_COSE_DISABLE_CONTENT_TYPE */

/* ------------------------------------------------------------------------
 * Inline implementations of public functions defined above.
 */
static inline void
t_cose_mac0_sign_init(struct t_cose_mac0_sign_ctx *me,
                      int32_t                     option_flags,
                      int32_t                     cose_algorithm_id)
{
    memset(me, 0, sizeof(*me));

#ifndef T_COSE_DISABLE_CONTENT_TYPE
    /* Only member for which 0 is not the empty state */
    me->content_type_uint = T_COSE_EMPTY_UINT_CONTENT_TYPE;
#endif

    me->cose_algorithm_id = cose_algorithm_id;
    me->option_flags      = option_flags;
}

static inline void
t_cose_mac0_set_signing_key(struct t_cose_mac0_sign_ctx *me,
                            struct t_cose_key           signing_key,
                            struct q_useful_buf_c       kid)
{
    me->kid         = kid;
    me->signing_key = signing_key;
}

static inline void
t_cose_mac0_verify_init(struct t_cose_mac0_verify_ctx *context,
                        int32_t                       option_flags)
{
    context->option_flags = option_flags;
    context->verify_key = T_COSE_NULL_KEY;
}

static inline void
t_cose_mac0_set_verify_key(struct t_cose_mac0_verify_ctx *context,
                           struct t_cose_key             verify_key)
{
    context->verify_key = verify_key;
}

#ifndef T_COSE_DISABLE_CONTENT_TYPE
static inline void
t_cose_mac0_set_content_type_uint(struct t_cose_mac0_sign_ctx *me,
                                  uint16_t                    content_type)
{
    me->content_type_uint = content_type;
}

static inline void
t_cose_mac0_set_content_type_tstr(struct t_cose_mac0_sign_ctx *me,
                                  const char                  *content_type)
{
    me->content_type_tstr = content_type;
}
#endif /* T_COSE_DISABLE_CONTENT_TYPE */

#ifdef __cplusplus
}
#endif

#endif /* __T_COSE_MAC0_H_ */
