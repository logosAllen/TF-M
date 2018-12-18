/*
 * token_main.h
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __TOKEN_MAIN_H__
#define __TOKEN_MAIN_H__

#include "useful_buf.h"
#include "attest_token.h"

/**
 * \file token_main.h
 *
 * \brief Example code and test driver for creating a token.
 */

/**
 * \brief Example main entry point to create an attestation token
 *
 * \param[in] nonce             Pointer and length of the nonce
 * \param[in] buffer            Pointer and length of buffer to
 *                              output the token into
 * \param[out] completed_token  Place to put pointer and length
 *                              of completed token
 *
 * \return various errors. See \ref attest_token_err_t.
 *
 * This creates an EAT/CWT format token. This will gather up the
 * internal claims and format them into a payload. Then it will sign
 * the payload in the COSE Sign1 format.
 */
enum attest_token_err_t token_main(struct useful_buf_c nonce,
                                   struct useful_buf buffer,
                                   struct useful_buf_c *completed_token);


#endif /* __TOKEN_MAIN_H__ */
