/*
 * token_test.h
 *
 * Copyright (c) 2018-2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __TOKEN_TEST_H__
#define __TOKEN_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \file token_test.h
 *
 * \brief Entry points for attestation token tests.
 */


/**
 * \brief Minimal token creation test using short-circuit signature.
 *
 * \return non-zero on failure.
 */
int minimal_test(void);


/**
 * \brief Test token size calculation.
 *
 * \return non-zero on failure.
 */
int minimal_get_size_test(void);


/**
 * \brief Pass too small a buffer and confirm correct error result.
 *
 * \return non-zero on failure.
 */
int buffer_too_small_test(void);
    
    
/**
 * \brief Test by checking signature values of claims.
 *
 * \return non-zero on failure.
 *
 * This is an extensive test that can compare the values in the token
 * to expected valued compiled into the test app from
 * token_test_values.h. All the values represented in \ref
 * attest_token_iat_simple_t and in \ref attest_token_sw_component_t
 * are checked.
 *
 */

int decode_test(void);


#ifdef __cplusplus
}
#endif

#endif /* __TOKEN_TEST_H__ */
