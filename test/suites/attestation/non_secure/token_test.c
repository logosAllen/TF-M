/*
 token_test.c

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

#include "token_test.h"
#include <stdio.h>
#include "attest_token.h"
#include "useful_vec.h"
#include "token_main.h"


int token_main_alt(uint32_t option_flag,
                   psa_invec nonce,
                   psa_outvec buffer,
                   psa_invec *completed_token)
{
    USEFUL_VEC_MAKE_STACK_UV(nonce2_storage, 68);
    psa_invec nonce2;

    nonce2 = useful_vec_copy(nonce2_storage, nonce);
    /* Now for the hack... */
    memcpy((uint8_t *)nonce2.base + nonce2.len, (uint8_t *) &option_flag, 4);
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
static const uint8_t expected_minimal_token[] = {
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
    0x6D, 0x0B, 0x38, 0xF6, 0x96, 0xB2, 0x4B
};


int minimal_test()
{
   int return_value = 0;
   USEFUL_VEC_MAKE_STACK_UV(token_storage, sizeof(expected_minimal_token));
   psa_invec completed_token;

   /* A fake hard coded nonce for this test */
   static const uint8_t nonce_bytes[] = {
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
      0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
   };

   return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN |
                                     TOKEN_OPT_OMIT_CLAIMS,
                                 USEFUL_VEC_FROM_BYTE_ARRAY_LITERAL(
                                     nonce_bytes),
                                 token_storage,
                                 &completed_token);
   if(return_value) {
      goto Done;
   }

   if(useful_vec_compare(completed_token,
                         USEFUL_VEC_FROM_BYTE_ARRAY_LITERAL(
                             expected_minimal_token))) {
      return_value = -3;
   }

Done:
   printf("Minimal test %d\n", return_value);
   return return_value;
}





int another_test()
{

    int return_value = 0;
    USEFUL_VEC_MAKE_STACK_UV(token_storage, 400);
    psa_invec completed_token;

    static const uint8_t nonce_bytes[] = {
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08
    }; /* A fake hard coded nonce for this test */

    return_value = token_main_alt(TOKEN_OPT_SHORT_CIRCUIT_SIGN,
                                  USEFUL_VEC_FROM_BYTE_ARRAY_LITERAL(
                                      nonce_bytes),
                                  token_storage,
                                  &completed_token);
    /* Nothing to compare this to yet */

Done:
    printf("Another test %d\n", return_value);
    return return_value;
}


