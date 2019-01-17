/*
 * token_test.c
 * Copyright (c) 2019, Arm Limited.
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#include "token_test.h"
#include <stdio.h>
#include "attest_token.h"
#include "useful_buf.h"
#include "token_main.h"
#include "psa_initial_attestation_api.h"
#include "t_cose_sign1_verify.h"
#include "attest_eat_defines.h"
#include "attest_token_decode.h"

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


int token_main_alt(uint32_t option_flag,
                   struct useful_buf_c nonce,
                   struct useful_buf buffer,
                   struct useful_buf_c *completed_token)
{
    USEFUL_BUF_MAKE_STACK_UB(nonce2_storage, 68);
    struct useful_buf_c nonce2;
    uint32_t res;

    nonce2 = useful_buf_copy(nonce2_storage, nonce);
    /* Now for the hack... */
    memcpy((uint8_t *)nonce2.ptr + nonce2.len, (uint8_t *) &option_flag, 4);
    nonce2.len += 4;

    if (buffer.ptr == NULL && buffer.len == INT32_MAX) {
        res = psa_initial_attest_get_token_size(nonce2.len,
                                                (uint32_t *)&buffer.len);
    } else {
        res = psa_initial_attest_get_token(nonce2.ptr,
                                           nonce2.len,
                                           buffer.ptr,
                                           (uint32_t *)&buffer.len);
    }

    completed_token->ptr = buffer.ptr;
    completed_token->len = buffer.len;

    return res;
}



/* A fake hard coded nonce for this test */
static const uint8_t nonce_bytes[] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
};


/*
 * This is the expected output for the minimal test. It is the result of
 creating a token with TOKEN_OPT_SHORT_CIRCUIT_SIGN and TOKEN_OPT_OMIT_CLAIMS
 set. The nonce is the above constant string nonce_bytes[].  The token
 output is completely deterministic.

 The implementation of TOKEN_OPT_SHORT_CIRCUIT_SIGN always uses the
 kid EF954B4BD9BDF670D0336082F5EF152AF8F35B6A6C00EFA6A9A71F49517E18C6.

 18(
    [
        h'A10126', // protected headers
        { // unprotected headers
            4: h'EF954B4BD9BDF670D0336082F5EF152AF8F35B6A6C00EFA6A9
                 A71F49517E18C6'
        },
        h'A13A000124FF5820010203040506070801020304050607080102030405
          0607080102030405060708',
        h'BD0990E025C671BF0FEB35D8908AF9E4F36706D04044BEB7325C2C
          A2753E4263BD0990E025C671BF0FEB35D8908AF9E4F36706D04044
          BEB7325C2CA2753E4263'
    ]
 )

 The above is in CBOR Diagnostic notation. See RFC 8152.
 */

static const uint8_t expected_minimal_token_bytes[] = {
    0xD2, 0x84, 0x43, 0xA1, 0x01, 0x26, 0xA1, 0x04,
    0x58, 0x20, 0xEF, 0x95, 0x4B, 0x4B, 0xD9, 0xBD,
    0xF6, 0x70, 0xD0, 0x33, 0x60, 0x82, 0xF5, 0xEF,
    0x15, 0x2A, 0xF8, 0xF3, 0x5B, 0x6A, 0x6C, 0x00,
    0xEF, 0xA6, 0xA9, 0xA7, 0x1F, 0x49, 0x51, 0x7E,
    0x18, 0xC6, 0x58, 0x28, 0xA1, 0x3A, 0x00, 0x01,
    0x24, 0xFF, 0x58, 0x20, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x07, 0x08, 0x58, 0x40, 0xBD, 0x09,
    0x90, 0xE0, 0x25, 0xC6, 0x71, 0xBF, 0x0F, 0xEB,
    0x35, 0xD8, 0x90, 0x8A, 0xF9, 0xE4, 0xF3, 0x67,
    0x06, 0xD0, 0x40, 0x44, 0xBE, 0xB7, 0x32, 0x5C,
    0x2C, 0xA2, 0x75, 0x3E, 0x42, 0x63, 0xBD, 0x09,
    0x90, 0xE0, 0x25, 0xC6, 0x71, 0xBF, 0x0F, 0xEB,
    0x35, 0xD8, 0x90, 0x8A, 0xF9, 0xE4, 0xF3, 0x67,
    0x06, 0xD0, 0x40, 0x44, 0xBE, 0xB7, 0x32, 0x5C,
    0x2C, 0xA2, 0x75, 0x3E, 0x42, 0x63
};




int minimal_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage,
                             sizeof(expected_minimal_token_bytes));
    struct useful_buf_c completed_token;
    struct useful_buf_c expected_token;

    return_value =
        token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN |
                           TOKEN_OPT_OMIT_CLAIMS,
                       USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(nonce_bytes),
                       token_storage,
                       &completed_token);
    if(return_value) {
        goto Done;
    }

    expected_token =
        USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(expected_minimal_token_bytes);

    if(useful_buf_compare(completed_token,expected_token)) {
       return_value = -3;
    }

Done:
    return return_value;
}


int minimal_get_size_test()
{
    int return_value = 0;
    /* Same as above, except NULL and INT32_MAX indicate size
       should be calculated */
    struct useful_buf token_storage = {NULL, INT32_MAX};
    struct useful_buf_c completed_token;

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN |
                                  TOKEN_OPT_OMIT_CLAIMS,
                                  USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);
    if(return_value) {
        goto Done;
    }

    if(completed_token.len != sizeof(expected_minimal_token_bytes)) {
        return_value = -4;
    }

Done:
    return return_value;
}





/* Doesn't omit claims */
int another_test()
{

    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage, 400);
    struct useful_buf_c completed_token;

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                                  USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);
    /* Nothing to compare this to yet */

    return return_value;
}


int buffer_too_small_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage, 100); /* too small on purpose */
    struct useful_buf_c completed_token;

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                                  USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);

    if(return_value != ATTEST_TOKEN_ERR_TOO_SMALL) {
        return_value = -1;
    } else {
        return_value = 0;
    }

    return return_value;
}


int check_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage,
                             sizeof(expected_minimal_token_bytes));
    struct useful_buf_c completed_token;

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN |
                                  TOKEN_OPT_OMIT_CLAIMS,
                                  USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);
    if(return_value) {
        goto Done;
    }


    struct useful_buf_c payload;
    return_value = t_cose_sign1_verify(0, 0, completed_token, &payload);

    QCBORDecodeContext decode_context;
    QCBORItem item;
    QCBORDecode_Init(&decode_context, payload, QCBOR_DECODE_MODE_NORMAL);
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_MAP) {
        goto Done;
    }
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uLabelType != QCBOR_TYPE_INT64 ||
       item.label.int64 != EAT_CBOR_ARM_LABEL_NONCE) {
        goto Done;
    }

    if(item.uDataType != QCBOR_TYPE_BYTE_STRING ||
       useful_buf_compare(item.val.string,
                          USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(nonce_bytes))) {
        goto Done;
    }

    return_value = 0;

Done:
    return return_value;
}


#define MAX_SW_COMPONENTS_FOR_TEST 4

int decode_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage, 400);
    struct useful_buf_c completed_token;
    struct attest_token_decode_context token_decode;
    struct useful_buf_c nonce;
    struct useful_buf_c ueid;
    struct useful_buf_c boot_seed;
    struct useful_buf_c hw_version;
    struct useful_buf_c implementation_id;
    int32_t caller_id;
    int64_t security_lifecycle;
    uint32_t num_sw_components;
    struct attest_token_sw_component sw_components[MAX_SW_COMPONENTS_FOR_TEST];


    /* -- Make a token with all the claims -- */
    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                             USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(nonce_bytes),
                                  token_storage,
                                  &completed_token);
    if(return_value) {
        goto Done;
    }

    /** -- Initialize and validate the signature on the token -- */
    attest_token_decode_init(&token_decode, T_COSE_OPT_ALLOW_SHORT_CIRCUIT);
    return_value = attest_token_decode_validate_token(&token_decode,
                                                      completed_token);
    if(return_value) {
        goto Done;
    }

    /* -- Get the all simple claims at once -- */
    return_value = attest_token_decode_get_iat_simple(&token_decode,
                                                      &nonce,
                                                      &ueid,
                                                      &boot_seed,
                                                      &hw_version,
                                                      &implementation_id,
                                                      &caller_id,
                                                      &security_lifecycle);
    if(return_value) {
        goto Done;
    }

    /* -- check valud of the caller_id claim -- */
    if(caller_id != 54321) {
        return_value = -1;
        goto Done;
    }

    /* -- check value of the nonce claim -- */
    if(useful_buf_compare(nonce,
                          USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(nonce_bytes))) {
        return_value = -2;
        goto Done;
    }

    /* -- check value of the hw_version claim -- */
    if(useful_buf_compare(hw_version,
                          USEFUL_BUF_FROM_SZ_LITERAL("1.2.4.8"))) {
        return_value = -3;
        goto Done;
    }

    /* -- See that the ueid claim is empty -- */
    /* Note that this may not be empty for real on-device tests */
    if(!useful_buf_c_is_null(ueid)) {
        return_value = -4;
        goto Done;
    }

    /* -- Get all the SW components -- */
    return_value = attest_token_get_num_sw_components(&token_decode,
                                                      &num_sw_components);
    if(return_value) {
        goto Done;
    }
    if(num_sw_components > MAX_SW_COMPONENTS_FOR_TEST) {
        return_value = -5;
        goto Done;
    }

    return_value = attest_token_get_sw_components(&token_decode,
                                                  sw_components,
                                                  num_sw_components);
    if(return_value) {
        goto Done;
    }

    /* -- Evaluate the SW components -- */
    if(useful_buf_compare(sw_components[0].type,
                          USEFUL_BUF_FROM_SZ_LITERAL("Component Type 1"))) {
        return_value = -6;
        goto Done;
    }

    if(useful_buf_compare(sw_components[1].type,
                          USEFUL_BUF_FROM_SZ_LITERAL("Component Type 2"))) {
        return_value = -7;
        goto Done;
    }


    if(useful_buf_compare(sw_components[0].signer_id,
                 (struct useful_buf_c){(uint8_t []){0x01,0x02,0x03}, 3})) {
        return_value = -8;
        goto Done;
    }

    if(useful_buf_compare(sw_components[1].signer_id,
                 (struct useful_buf_c){(uint8_t []){0xf3,0xf2,0xf3}, 3})) {
        return_value = -9;
        goto Done;
    }

    return_value = 0;


Done:
    return return_value;
}
