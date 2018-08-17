/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "attestation_ns_tests.h"
#include "psa_initial_attestation_api.h"
#include "secure_fw/services/initial_attestation/attestation.h"
#include "bl2/include/tfm_boot_status.h"
#include "tfm_api.h"
#include <string.h>
#include <stdlib.h>

#define TOO_SMALL_TOKEN_BUFFER 16

/* Define test suite for attestation service tests */
/* List of tests */
static void tfm_attest_test_1001(struct test_result_t *ret);
static void tfm_attest_test_1002(struct test_result_t *ret);

static struct test_t attestation_interface_tests[] = {
    {&tfm_attest_test_1001, "TFM_ATTEST_TEST_1001",
     "Get attestation token and check claims", {0} },
    {&tfm_attest_test_1002, "TFM_ATTEST_TEST_1002",
     "Negative test cases for initial attestation service", {0} },
};

/* This function iterates over the TLV fields in the attestation token and
 * look for the location of the specified TLV type.
 */
static uint32_t attest_get_tlv_data(uint8_t  *token_buf,
                                    uint8_t   minor_type,
                                    uint8_t  **tlv_data_ptr)
{
    struct shared_data_tlv_header *tlv_header;
    struct shared_data_tlv_entry  *tlv_entry;
    uint8_t *tlv_end;
    uint8_t *tlv_curr;
    uint32_t found = 0;

    tlv_header = (struct shared_data_tlv_header *)token_buf;
    if (tlv_header->tlv_magic != SHARED_DATA_TLV_INFO_MAGIC) {
        return 1;
    }
    /* Get the boundaries of TLV section */
    tlv_end  = &token_buf[0] + tlv_header->tlv_tot_len;
    tlv_curr = &token_buf[0] + sizeof(struct shared_data_tlv_header);

    /* Iterates over the TLV section and copy TLVs with requested major
     * type to the provided buffer.
     */
    for(; tlv_curr < tlv_end; tlv_curr += tlv_entry->tlv_len) {
        tlv_entry = (struct shared_data_tlv_entry *)tlv_curr;
        if (tlv_entry->tlv_minor_type == minor_type) {
            *tlv_data_ptr = (uint8_t *)tlv_entry +
                            sizeof(struct shared_data_tlv_entry);
            found = 1;
            break;
        }
    }

    if (found != 1) {
        return 1;
    }

    return 0;
}

static uint32_t generate_challenge(uint32_t bytes, uint8_t *buf)
{
    uint32_t random_value;
    uint8_t  *p_buf = buf;

    while (bytes) {
        /* FixMe: use a valid source to generate random values */
        random_value = rand();

        if (bytes >= sizeof(random_value)) {
            memcpy(p_buf, &random_value, sizeof(random_value));
            bytes -= sizeof(random_value);
            p_buf += sizeof(random_value);
        } else {
            memcpy(p_buf, &random_value, bytes);
            bytes = 0;
        }
    }

    return 0;
}

void
register_testsuite_ns_attestation_interface(struct test_suite_t *p_test_suite)
{
    uint32_t list_size;

    list_size = (sizeof(attestation_interface_tests) /
                 sizeof(attestation_interface_tests[0]));

    set_testsuite("Initial Attestation Service secure interface tests"
                  "(TFM_ATTEST_TEST_1XXX)",
                  attestation_interface_tests, list_size, p_test_suite);
}

static void tfm_attest_test_1001(struct test_result_t *ret)
{
    enum psa_attest_err_t err;
    uint8_t  token_buffer[TEST_TOKEN_SIZE];
    uint32_t token_size = TEST_TOKEN_SIZE;
    static uint8_t challenge_buffer[PSA_INITIAL_ATTEST_CHALLENGE_SIZE];
    static uint8_t boot_seed_buffer[BOOT_SEED_SIZE] = {BOOT_SEED_FOR_TEST};
    static uint8_t device_id_buffer[DEVICE_ID_SIZE] = {DEVICE_ID_FOR_TEST};
    uint8_t *tlv_data_ptr;
    uint32_t res;
    int32_t caller_id;

    generate_challenge(PSA_INITIAL_ATTEST_CHALLENGE_SIZE, challenge_buffer);

    /* Get attestation token */
    err = psa_initial_attest_get_token(challenge_buffer, token_buffer,
                                       &token_size);
    if (err != PSA_ATTEST_ERR_SUCCESS) {
        TEST_FAIL("Get token failed");
        return;
    }

    /* Check IMAGE HASH
     * The image hash cannot be retrieved from image manifest if code runs in
     * NS context, because the image header resides in S memory area.
     */
    res = attest_get_tlv_data(token_buffer, TLV_MINOR_IAS_S_NS_SHA256,
                              &tlv_data_ptr);
    if(res != 0) {
        TEST_FAIL("Missing claim: TLV_MINOR_IAS_S_NS_SHA256");
        return;
    }

    /* Check BOOT_SEED */
    res = attest_get_tlv_data(token_buffer, TLV_MINOR_IAS_BOOT_SEED,
                              &tlv_data_ptr);
    if(res != 0) {
        TEST_FAIL("Missing claim: TLV_MINOR_IAS_BOOT_SEED");
        return;
    }
    if (memcmp(tlv_data_ptr, boot_seed_buffer, BOOT_SEED_SIZE) != 0) {
        TEST_FAIL("Faulty claim: TLV_MINOR_IAS_BOOT_SEED");
        return;
    }

    /* Check DEVICE_ID */
    res = attest_get_tlv_data(token_buffer, TLV_MINOR_IAS_DEVICE_ID,
                              &tlv_data_ptr);
    if(res != 0) {
        TEST_FAIL("Missing claim: TLV_MINOR_IAS_DEVICE_ID");
        return;
    }
    if (memcmp(tlv_data_ptr, device_id_buffer, DEVICE_ID_SIZE) != 0) {
        TEST_FAIL("Faulty claim: TLV_MINOR_IAS_DEVICE_ID");
        return;
    }

    /* Check CHALLENGE */
    res = attest_get_tlv_data(token_buffer, TLV_MINOR_IAS_CHALLENGE,
                              &tlv_data_ptr);
    if(res != 0) {
        TEST_FAIL("Missing claim: TLV_MINOR_IAS_CHALLENGE");
        return;
    }
    if (memcmp(tlv_data_ptr, challenge_buffer,
               PSA_INITIAL_ATTEST_CHALLENGE_SIZE) != 0) {
        TEST_FAIL("Faulty claim: TLV_MINOR_IAS_CHALLENGE");
        return;
    }

    /* Check CALLER ID */
    res = attest_get_tlv_data(token_buffer, TLV_MINOR_IAS_CALLER_ID,
                              &tlv_data_ptr);
    if(res != 0) {
        TEST_FAIL("Missing claim: TLV_MINOR_IAS_CALLER_ID");
        return;
    }
    caller_id = *((int32_t *)tlv_data_ptr);
    if (!TFM_CLIENT_ID_IS_NS(caller_id)) {
        TEST_FAIL("Faulty claim: TLV_MINOR_IAS_CALLER_ID");
        return;
    }

    ret->val = TEST_PASSED;
}

/**
 * \brief Negative tests for initial attestation service
 */
static void tfm_attest_test_1002(struct test_result_t *ret)
{
    enum psa_attest_err_t err;
    uint8_t token_buffer[TEST_TOKEN_SIZE];
    uint32_t token_size = TEST_TOKEN_SIZE;
    static uint8_t challenge_buffer[PSA_INITIAL_ATTEST_CHALLENGE_SIZE];

    /* Call with NULL pointer as challenge object pointer */
    err = psa_initial_attest_get_token(0, token_buffer, &token_size);

    if (err != PSA_ATTEST_ERR_INVALID_INPUT) {
        TEST_FAIL("Attestation should fail with NULL pointer as challenge obj");
        return;
    }

    /* Call with smaller buffer size than size of test token */
    token_size = TOO_SMALL_TOKEN_BUFFER;
    err = psa_initial_attest_get_token(challenge_buffer, token_buffer,
                                       &token_size);

    if (err == PSA_ATTEST_ERR_SUCCESS) {
        TEST_FAIL("Attestation should fail with small buffer");
        return;
    }

    ret->val = TEST_PASSED;
}
