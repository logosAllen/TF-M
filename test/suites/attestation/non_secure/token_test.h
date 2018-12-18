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



/*
 Tests return 0 on success.
 To figure out non-zero error codes
 read the source of the test.
 */

int minimal_test(void);

int check_test(void);

int minimal_get_size_test(void);

int another_test(void);

int buffer_too_small_test(void);

int decode_test(void);



#endif /* __TOKEN_TEST_H__ */
