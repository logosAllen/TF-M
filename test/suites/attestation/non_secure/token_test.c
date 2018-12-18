/*
 * token_test.c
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
#include "t_cose_sign1_verify.h"
#include "eat_attest_defines.h"


int token_main_alt(uint32_t option_flag,
                   struct useful_buf_c nonce,
                   struct useful_buf buffer,
                   struct useful_buf_c *completed_token)
{
    USEFUL_BUF_MAKE_STACK_UB(nonce2_storage, 68);
    struct useful_buf_c nonce2;

    nonce2 = useful_buf_copy(nonce2_storage, nonce);
    /* Now for the hack... */
    memcpy((uint8_t *)nonce2.ptr + nonce2.len, (uint8_t *) &option_flag, 4);
    nonce2.len += 4;

    return token_main(nonce2, buffer, completed_token);
}

/*
 * This is the expected output for the minimal test
 * 18(
 *   [
 *     h'A10126',
 *     {
 *        4: h'512F5DADBF374EB1ABE8CF9829B8DAB5D05668CE79BD4F34417509F07451AC4B'
 *     },
 *     h'A1182C5820010203040506070801020304050607080102030405060708010203040
 *       5060708',
 *     h'391F5E41B8F4ED39DF65E1E803386C64E19A173A2C093CADAB6D0B38F696B24B391
 *       F5E41B8F4ED39DF65E1E803386C64E19A173A2C093CADAB6D0B38F696B24B'
 *   ]
 * )
 *
 * {
 *   44: h'0102030405060708010203040506070801020304050607080102030405060708'
 * }
 */
static const uint8_t expected_minimal_token_bytes[] = {
    0xD2, 0x84, 0x43, 0xA1, 0x01, 0x26, 0xA2, 0x04,
    0x58, 0x20, 0x03, 0xD3, 0xC1, 0x4E, 0x02, 0x22,
    0x90, 0x39, 0xDB, 0xCB, 0xE3, 0xF4, 0x05, 0xF3,
    0xA8, 0x41, 0x37, 0xBD, 0x06, 0x2C, 0x2A, 0xE2,
    0xA7, 0xF7, 0x66, 0x88, 0x20, 0x97, 0x9B, 0xD8,
    0x95, 0x81, 0x3A, 0x00, 0x84, 0x5F, 0xEC, 0xF5,
    0x58, 0x25, 0xA1, 0x18, 0x2C, 0x58, 0x20, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x58,
    0x40, 0x39, 0x1F, 0x5E, 0x41, 0xB8, 0xF4, 0xED,
    0x39, 0xDF, 0x65, 0xE1, 0xE8, 0x03, 0x38, 0x6C,
    0x64, 0xE1, 0x9A, 0x17, 0x3A, 0x2C, 0x09, 0x3C,
    0xAD, 0xAB, 0x6D, 0x0B, 0x38, 0xF6, 0x96, 0xB2,
    0x4B, 0x39, 0x1F, 0x5E, 0x41, 0xB8, 0xF4, 0xED,
    0x39, 0xDF, 0x65, 0xE1, 0xE8, 0x03, 0x38, 0x6C,
    0x64, 0xE1, 0x9A, 0x17, 0x3A, 0x2C, 0x09, 0x3C,
    0xAD, 0xAB, 0x6D, 0x0B, 0x38, 0xF6, 0x96, 0xB2,
    0x4B

    /*


    0xD2, 0x84, 0x43, 0xA1, 0x01, 0x26, 0xA1, 0x04, 0x58, 0x20,
    0x51, 0x2F, 0x5D, 0xAD, 0xBF, 0x37, 0x4E, 0xB1, 0xAB, 0xE8,
    0xCF, 0x98, 0x29, 0xB8, 0xDA, 0xB5, 0xD0, 0x56, 0x68, 0xCE,
    0x79, 0xBD, 0x4F, 0x34, 0x41, 0x75, 0x09, 0xF0, 0x74, 0x51,
    0xAC, 0x4B, 0x58, 0x25, 0xA1, 0x18, 0x2C, 0x58, 0x20, 0x01,
    0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04, 0x05,
    0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x58, 0x40, 0x39, 0x1F, 0x5E, 0x41, 0xB8, 0xF4, 0xED,
    0x39, 0xDF, 0x65, 0xE1, 0xE8, 0x03, 0x38, 0x6C, 0x64, 0xE1,
    0x9A, 0x17, 0x3A, 0x2C, 0x09, 0x3C, 0xAD, 0xAB, 0x6D, 0x0B,
    0x38, 0xF6, 0x96, 0xB2, 0x4B, 0x39, 0x1F, 0x5E, 0x41, 0xB8,
    0xF4, 0xED, 0x39, 0xDF, 0x65, 0xE1, 0xE8, 0x03, 0x38, 0x6C,
    0x64, 0xE1, 0x9A, 0x17, 0x3A, 0x2C, 0x09, 0x3C, 0xAD, 0xAB,
    0x6D, 0x0B, 0x38, 0xF6, 0x96, 0xB2, 0x4B*/
};


int minimal_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage,
                             sizeof(expected_minimal_token_bytes));
    struct useful_buf_c completed_token;
    struct useful_buf_c expected_token;

    /* A fake hard coded nonce for this test */
    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    };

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
    printf("Minimal test %d\n", return_value);
    return return_value;
}


int minimal_get_size_test()
{
    int return_value = 0;
    /* Same as above, except NULL and INT32_MAX indicate size
       should be calculated */
    struct useful_buf token_storage = {NULL, INT32_MAX};
    struct useful_buf_c completed_token;

    /* A fake hard coded nonce for this test */
    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    };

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
    printf("Minimal get size test %d\n", return_value);
    return return_value;
}





/* Doesn't omit claims */
int another_test()
{

    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage, 400);
    struct useful_buf_c completed_token;

    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    }; /* A fake hard coded nonce for this test */

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                                  USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);
    /* Nothing to compare this to yet */

    printf("Another test %d\n", return_value);
    return return_value;
}


int buffer_too_small_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage, 100); /* too small on purpose */
    struct useful_buf_c completed_token;

    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    }; /* A fake hard coded nonce for this test */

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

    printf("buffer_too_small_test %d\n", return_value);
    return return_value;
}


int check_test()
{
    int return_value = 0;
    USEFUL_BUF_MAKE_STACK_UB(token_storage,
                             sizeof(expected_minimal_token_bytes));
    struct useful_buf_c completed_token;

    /* A fake hard coded nonce for this test */
    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    };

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
    return_value = t_cose_sign1_verify(0, completed_token, &payload);

    QCBORDecodeContext decode_context;
    QCBORItem item;
    QCBORDecode_Init(&decode_context, payload, QCBOR_DECODE_MODE_NORMAL);
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uDataType != QCBOR_TYPE_MAP) {
        goto Done;
    }
    QCBORDecode_GetNext(&decode_context, &item);
    if(item.uLabelType != QCBOR_TYPE_INT64 ||
       item.label.int64 != EAT_CBOR_LABEL_NONCE) {
        goto Done;
    }

    if(item.uDataType != QCBOR_TYPE_BYTE_STRING ||
       useful_buf_compare(item.val.string,
                          USEFUL_BUF_FROM_BYTE_ARRAY_LITERAL(nonce_bytes))) {
        goto Done;
    }

    return_value = 0;


Done:
    printf("Minimal test %d\n", return_value);
    return return_value;
}

