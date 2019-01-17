/*
 token_test.c

 * Copyright 2018, Laurence Lundblade
 * Copyright (c) 2019, Arm Limited.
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
#include "psa_initial_attestation_api.h"


int token_main_alt(uint32_t option_flag,
                   psa_invec nonce,
                   psa_outvec buffer,
                   psa_invec *completed_token)
{
    USEFUL_VEC_MAKE_STACK_UV(nonce2_storage, 68);
    psa_invec nonce2;
    uint32_t res;

    nonce2 = useful_vec_copy(nonce2_storage, nonce);
    /* Now for the hack... */
    memcpy((uint8_t *)nonce2.base + nonce2.len, (uint8_t *) &option_flag, 4);
    nonce2.len += 4;

    res = psa_initial_attest_get_token(nonce2.base,
                                       nonce2.len,
                                       buffer.base,
                                       (uint32_t *)&buffer.len);

    completed_token->base = buffer.base;
    completed_token->len  = buffer.len;

    return res;
}

/*
 * This is the expected output for the minimal test
 * 18(
 *   [
 *     h'A10126',
 *     {
 *        4: h'512F5DADBF374EB1ABE8CF9829B8DAB5D05668CE79BD4F34417509F07451AC4B'
 *     },
 *     h'A10B58200102030405060708010203040506070801020304050607080102030405
 *       060708',
 *     h'C29DD725828790B9EF62FF5A95E618E5F2A509CD75D165465E49F5589C766E02C2
 *       9DD725828790B9EF62FF5A95E618E5F2A509CD75D165465E49F5589C766E02'
 *   ]
 * )
  *
 * {
 *   11: h'0102030405060708010203040506070801020304050607080102030405060708'
 * }
 */
static const uint8_t expected_minimal_token[] = {
    0xD2, 0x84, 0x43, 0xA1, 0x01, 0x26, 0xA1, 0x04, 0x58, 0x20,
    0x51, 0x2F, 0x5D, 0xAD, 0xBF, 0x37, 0x4E, 0xB1, 0xAB, 0xE8,
    0xCF, 0x98, 0x29, 0xB8, 0xDA, 0xB5, 0xD0, 0x56, 0x68, 0xCE,
    0x79, 0xBD, 0x4F, 0x34, 0x41, 0x75, 0x09, 0xF0, 0x74, 0x51,
    0xAC, 0x4B, 0x58, 0x24, 0xA1, 0x0B, 0x58, 0x20, 0x01, 0x02,
    0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04,
    0x05, 0x06, 0x07, 0x08, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
    0x07, 0x08, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x58, 0x40, 0xC2, 0x9D, 0xD7, 0x25, 0x82, 0x87, 0x90, 0xB9,
    0xEF, 0x62, 0xFF, 0x5A, 0x95, 0xE6, 0x18, 0xE5, 0xF2, 0xA5,
    0x09, 0xCD, 0x75, 0xD1, 0x65, 0x46, 0x5E, 0x49, 0xF5, 0x58,
    0x9C, 0x76, 0x6E, 0x02, 0xC2, 0x9D, 0xD7, 0x25, 0x82, 0x87,
    0x90, 0xB9, 0xEF, 0x62, 0xFF, 0x5A, 0x95, 0xE6, 0x18, 0xE5,
    0xF2, 0xA5, 0x09, 0xCD, 0x75, 0xD1, 0x65, 0x46, 0x5E, 0x49,
    0xF5, 0x58, 0x9C, 0x76, 0x6E, 0x02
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

/* Done: */
    printf("Another test %d\n", return_value);
    return return_value;
}


