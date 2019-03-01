/*
 * token_test_values.h
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __TOKEN_TEST_VALUES_H__
#define __TOKEN_TEST_VALUES_H__

/**
 * \file token_test_values.h
 *
 * \brief Expected values for test suite.
 *
 * This is a bunch of made up values for hard-coded test cases for
 * attestation tokens.
 *
 * Individual tests can be skipped as follows.
 *  - #define text strings as \c NULL
 *  - #define binary strings as \c NULL_Q_USEFUL_BUF_C
 *  - #define the integer value as \c INT32_MAX
 *
 * It is assumed that the expected value for any test will never be
 * any of these.
 *
 * Individual test can also be made to return values that are not
 * fixed at compile time by defining them to be a function and
 * implementing the funciton.  Here are examples for the three types:
 *
 *      struct q_useful_buf_c get_expected_nonce(void);
 *      #define TOKEN_TEST_VALUE_NONCE get_expected_nonce()
 *
 *      const char *get_expected_hw_version(void);
 *      #define TOKEN_TEST_VALUE_HW_VERSION get_expected_hw_version()
 *
 *      uint32_t get_expected_client_id(void);
 *      #define TOKEN_TEST_VALUE_CLIENT_ID get_expected_client_id()
 *
 * The initialization value for byte strings uses a compound literal
 * to create the \c ptr and \c len for a \c struct \c q_useful_buf_c.
 * They are a bit ugly, but they work and setting up this way allows
 * the literal value to be replaced by a function call for dynamic
 * expected values.
 *
 * The first part of the compound literal is the value of the
 * bytes. The second is an integer that is the length, the number of
 * bytes. They length must be the number of bytes in the first.
 */


/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_NONCE \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_UEID \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x21, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_BOOT_SEED \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x31, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }

/* A text string mostly in EAN 13 format */
#define TOKEN_TEST_VALUE_HW_VERSION "4 003994 155486"

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_IMPLEMENTATION_ID \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x41, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }

/* An integer (can be positive or negative */
#define TOKEN_TEST_VALUE_CLIENT_ID  589

/* A small unsigned integer */
#define TOKEN_TEST_VALUE_SECURITY_LIFECYCLE  4

/* Text string naming the profile definition */
#define TOKEN_TEST_VALUE_PROFILE_DEFINITION  "psa_tfm-profile-1.md"

/* Text string with verification URL or similar */
#define TOKEN_TEST_VALUE_ORIGINATION  \
                        "https://verification.attestationtoken.com"





/* Define this as either 1 or 2 depending on how many
 SW components are to be checked. The test code supports
 checking either 1 or 2, but not 3. If set to 1 then
 only xxx_SWC1_xxx values are checked for. If set
 to 2, then both xxx_SWC1_xxx and xxx_SWC2_xxx are
 checked.
 */
#define TOKEN_TEST_VALUE_NUM_SWC 2

/* Text string */
#define TOKEN_TEST_VALUE_SWC1_TYPE "type library"

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_SWC1_MEASUREMENT \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x51, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }
/* Small unsigned integer */
#define TOKEN_TEST_VALUE_SWC1_EPOCH 2

/* Text string */
#define TOKEN_TEST_VALUE_SWC1_VERSION "v1.2.4.8"

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_SWC1_SIGNER_ID \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x61, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }
/* Text string */
#define TOKEN_TEST_VALUE_SWC1_MEASUREMENT_DESC "execute-in-place-rom"



/* Text string */
#define TOKEN_TEST_VALUE_SWC2_TYPE "type service"

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_SWC2_MEASUREMENT \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x71, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }
/* Small unsigned integer */
#define TOKEN_TEST_VALUE_SWC2_EPOCH 4

/* Text string */
#define TOKEN_TEST_VALUE_SWC2_VERSION "v3.9.27"

/* A 32 byte mostly random value. Binary. */
#define TOKEN_TEST_VALUE_SWC2_SIGNER_ID \
    (struct q_useful_buf_c) {\
        (uint8_t[]){ \
            0x81, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, \
            0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08  \
        },\
        32\
    }

/* Text string */
#define TOKEN_TEST_VALUE_SWC2_MEASUREMENT_DESC "dynamically-loaded"


#endif /* __TOKEN_TEST_VALUES_H__ */
