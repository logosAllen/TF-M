/*
 * attest_token_decode.h
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */
#ifndef __ATTEST_TOKEN_DECODE_H__
#define __ATTEST_TOKEN_DECODE_H__

#include "useful_buf.h"
#include <stdbool.h>
#include "attest_token.h"
#include "attest_eat_defines.h"


/*
 TODO:

 The comments and documentation in this file
 are truthful, but not complete.

 They will be completed relatively soon, but
 it takes time to write them, check that they
 render correct in Doxygen, spell and grammar
 check them in Word and format them with
 the leading "*", line up parameter columns,
 wrap to 80 colums in a pretty way.

 The code is checked in in this incomplete
 state to meet deadlines and facilitate
 code reviews.

 So review the code, not the formatting
 and comments.
 */


struct attest_token_decode_context {
    /* PRIVATE DATA STRUCTURE. USE ACCESSOR FUNCTIONS. */
    uint32_t options;
    struct useful_buf_c payload; /* NULL if not valid */
    uint32_t num_sw_components;

    QCBORDecodeContext decode_context;

    enum attest_token_err_t last_error;

};



/* Must be called onceat least once.
   Can be called a second time to change options.
   Calling a second time clears any configuration or in process
 decoding */
void attest_token_decode_init(struct attest_token_decode_context *me,
                              uint32_t options);



/* One way to set the public key to verify. May have other ways to make
 public keys available.
 May have some way to set up key id matching. Can be called once
 to set up the context for multiple verifications
 */
enum attest_token_err_t
attest_token_decode_set_pub_key(struct attest_token_decode_context *me,
                                struct useful_buf cose_pub_key);


/* Call this to set the token to work on and validate it signature.
   The token is remembered in the decode context and is parsed for
 all the get calls.

  Any error code is remembered in decode context. Get functions
 can be called and they will just return the same error.
 You can wait until all getting is done and then check the error.
 or check on each call
 */
enum attest_token_err_t
attest_token_decode_validate_token(struct attest_token_decode_context *me,
                                   struct useful_buf_c token);





/* Get a top-level claim, by integer label that is a bstr */
enum attest_token_err_t
attest_token_decode_get_bstr(struct attest_token_decode_context *me,
                             int32_t label,
                             struct useful_buf_c *claim);


enum attest_token_err_t
attest_token_decode_get_tstr(struct attest_token_decode_context *me,
                             int32_t label,
                             struct useful_buf_c *claim);

/* Call this if the expected values are between INT64_MIN and INT64_MAX. If the
 value is outside this range, an error will be returned.
 */
enum attest_token_err_t
attest_token_decode_get_int(struct attest_token_decode_context *me,
                            int32_t label,
                            int64_t *claim);


/* Call this if the expected values are between 0 and MAX_UINT64.

 If the value is outside this range, an error will be returned.
 */
enum attest_token_err_t
attest_token_decode_get_uint(struct attest_token_decode_context *me,
                             int32_t label,
                             uint64_t *claim);





/*
 Batch fetch of all simple data items in a token
 */
enum attest_token_err_t
attest_token_decode_get_iat_simple(struct attest_token_decode_context *me,
                                   struct useful_buf_c *nonce,
                                   struct useful_buf_c *ueid,
                                   struct useful_buf_c *boot_seed,
                                   struct useful_buf_c *hw_version,
                                   struct useful_buf_c *implementation_id,
                                   int32_t *caller_id,
                                   int64_t *security_lifecycle);

/*
 Get the nonce out of the token.
 */
static enum attest_token_err_t
attest_token_decode_get_nonce(struct attest_token_decode_context *me,
                              struct useful_buf_c *nonce);

/*
 Get the boot seed out of the token
 */
static enum attest_token_err_t
attest_token_decode_get_boot_seed(struct attest_token_decode_context *me,
                                  struct useful_buf_c *seed);

/*
 Get the UEID out of the token
 */
static enum attest_token_err_t
attest_token_decode_get_ueid(struct attest_token_decode_context *me,
                             struct useful_buf_c *ueid);


/*
 Get the HW Version out of the token

 This is a text string, but it is returned as a pointer
 and length, not NULL terminated.
 */
static enum attest_token_err_t
attest_token_decode_get_hw_version(struct attest_token_decode_context *me,
                                   struct useful_buf_c *hw_version);


/*
 Get the implementation ID out of the token
 */
static enum attest_token_err_t
attest_token_decode_get_implementation_id(struct attest_token_decode_context*me,
                                        struct useful_buf_c *implementation_id);

/*
 Get the caller ID out of the token.

 returns ATTEST_TOKEN_ERR_INTEGER_VALUE if integer is larger
 or smaller than will fit in an int32_t.
 */
static enum attest_token_err_t
attest_token_decode_get_caller_id(struct attest_token_decode_context *me,
                                  int32_t *caller_id);


/*
 Get the security lifecycle out of the token.
 */
static enum attest_token_err_t
attest_token_decode_get_security_lifecycle(
    struct attest_token_decode_context *me,
    int64_t *lifecycle);


/* labels EAT_CBOR_ARM_LABEL_ORIGINATION and
 EAT_CBOR_ARM_LABEL_PROFILE_DEFINITION are defined
 but not yet used */


/*
 Structure to hold one SW component

 About 50 bytes on a 32-bit machine and 100 on a 64-bit machine.
 */
struct attest_token_sw_component {
    struct useful_buf_c measurement; /* binary string */
    struct useful_buf_c measurement_description; /* text string */
    struct useful_buf_c type; /* text string */
    struct useful_buf_c signer_id; /* binary string */
    struct useful_buf_c version; /* text string */
    union {
        bool valid; /* true if epoch was in token */
        int  value; /* epoch, valid only if valid is true */
    } epoch;
};


/*
 Get the number of SW components in the token
 */
enum attest_token_err_t
attest_token_get_num_sw_components(struct attest_token_decode_context *me,
                                       uint32_t *num);

/*
 Get all the SW components in the token
 */
enum attest_token_err_t
attest_token_get_sw_components(struct attest_token_decode_context *me,
                               struct attest_token_sw_component *sw_components,
                               size_t size_of_sw_components);

/*
 Get the last decode error
 */
static enum attest_token_err_t
attest_token_decode_get_error(struct attest_token_decode_context *me);






/* inline implementations */

static inline enum attest_token_err_t
attest_token_decode_get_error(struct attest_token_decode_context *me)
{
    return me->last_error;
}


static inline enum attest_token_err_t
attest_token_decode_get_nonce(struct attest_token_decode_context *me,
                              struct useful_buf_c *nonce)
{
    return attest_token_decode_get_bstr(me,
                                        EAT_CBOR_ARM_LABEL_NONCE,
                                        nonce);
}


static inline enum attest_token_err_t
attest_token_decode_get_ueid(struct attest_token_decode_context *me,
                             struct useful_buf_c *ueid)
{
    return attest_token_decode_get_bstr(me, EAT_CBOR_ARM_LABEL_UEID, ueid);
}


static inline enum attest_token_err_t
attest_token_decode_get_boot_seed(struct attest_token_decode_context *me,
                                  struct useful_buf_c *boot_seed)
{
    return attest_token_decode_get_bstr(me,
                                        EAT_CBOR_ARM_LABEL_BOOT_SEED,
                                        boot_seed);
}


static inline enum attest_token_err_t
attest_token_decode_get_hw_version(struct attest_token_decode_context *me,
                                   struct useful_buf_c *hw_version)
{
    return attest_token_decode_get_tstr(me,
                                        EAT_CBOR_ARM_LABEL_HW_VERSION,
                                        hw_version);
}


static inline enum attest_token_err_t
attest_token_decode_get_implementation_id(struct attest_token_decode_context*me,
                                          struct useful_buf_c*implementation_id)
{
    return attest_token_decode_get_bstr(me,
                                        EAT_CBOR_ARM_LABEL_IMPLEMENTATION_ID,
                                        implementation_id);
}


static inline enum attest_token_err_t
attest_token_decode_get_caller_id(struct attest_token_decode_context *me,
                                  int32_t *caller_id)
{
    int return_value;
    int64_t caller_id_64;

    return_value = attest_token_decode_get_int(me,
                                               EAT_CBOR_ARM_LABEL_CLIENT_ID,
                                               &caller_id_64);
    if(caller_id_64 > INT32_MAX || caller_id_64 < INT32_MIN) {
        return_value = ATTEST_TOKEN_ERR_INTEGER_VALUE;
        goto Done;
    }
    *caller_id = (int32_t)caller_id_64;

Done:
    return return_value;
}


static inline enum attest_token_err_t
attest_token_decode_get_security_lifecycle(
    struct attest_token_decode_context *me,
    int64_t *security_lifecycle)
{
    return attest_token_decode_get_int(me,
                                       EAT_CBOR_ARM_LABEL_SECURITY_LIFECYCLE,
                                       security_lifecycle);
}

#endif /* __ATTEST_TOKEN_DECODE_H__ */
