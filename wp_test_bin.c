/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

#include "psa/crypto.h"

#define NUMBER_OF_ELEMENTS_OF(x) (sizeof(x)/sizeof(*x))

__asm__ (
    ".section \".rodata\"\n"
    ".align 4\n"
    ".globl __wp_test_payload_0_start\n"
    "__wp_test_payload_0_start:\n"
    "    .incbin \"wp_test_payload_0.bin\"\n"
    ".globl __wp_test_payload_0_end\n"
    "__wp_test_payload_0_end:\n"
    ".section \".text\"\n"
);

__asm__ (
    ".section \".rodata\"\n"
    ".align 4\n"
    ".globl __wp_test_payload_1_start\n"
    "__wp_test_payload_1_start:\n"
    "    .incbin \"wp_test_payload_1.bin\"\n"
    ".globl __wp_test_payload_1_end\n"
    "__wp_test_payload_1_end:\n"
    ".section \".text\"\n"
);

extern const char __wp_test_payload_0_start[], __wp_test_payload_0_end[];
extern const char __wp_test_payload_1_start[], __wp_test_payload_1_end[];

/**
 * @brief Public key for SECP384R1 to be used in the set of tests
 *        in wp_test_payload_0.bin, i.e. all trying with the same key
 * 
 */
static const uint8_t secp384r1_pub[] = {
    0x04, 0x2D, 0xA5, 0x7D, 0xDA, 0x10, 0x89, 0x27, 0x6A, 0x54, 0x3F, 0x9F, 0xFD, 0xAC, 0x0B, 0xFF,
    0x0D, 0x97, 0x6C, 0xAD, 0x71, 0xEB, 0x72, 0x80, 0xE7, 0xD9, 0xBF, 0xD9, 0xFE, 0xE4, 0xBD, 0xB2,
    0xF2, 0x0F, 0x47, 0xFF, 0x88, 0x82, 0x74, 0x38, 0x97, 0x72, 0xD9, 0x8C, 0xC5, 0x75, 0x21, 0x38,
    0xAA, 0x4B, 0x6D, 0x05, 0x4D, 0x69, 0xDC, 0xF3, 0xE2, 0x5E, 0xC4, 0x9D, 0xF8, 0x70, 0x71, 0x5E,
    0x34, 0x88, 0x3B, 0x18, 0x36, 0x19, 0x7D, 0x76, 0xF8, 0xAD, 0x96, 0x2E, 0x78, 0xF6, 0x57, 0x1B,
    0xBC, 0x74, 0x07, 0xB0, 0xD6, 0x09, 0x1F, 0x9E, 0x4D, 0x88, 0xF0, 0x14, 0x27, 0x44, 0x06, 0x17,
    0x4F,
};

#ifndef TEST_LOG
#define TEST_LOG(...) printf(__VA_ARGS__)
#endif

#ifndef TEST_FAIL
#define TEST_FAIL(...)           \
    do {                         \
        TEST_LOG(__VA_ARGS__);   \
        exit(1);                 \
    } while (0)
#endif

#define parse_assert(cond, ...)  \
    do {                         \
      if (!(cond)) {             \
        TEST_LOG(__VA_ARGS__);   \
        return false;            \
      }                          \
    } while (0)

static inline bool parse_signature_from_rfc5480_encoding(const uint8_t *sig,
                                                         size_t sig_len,
                                                         uint8_t *r_s_pair,
                                                         size_t r_s_pair_len)
{
  const uint8_t *start = NULL;
  size_t len_to_copy = 0;

  parse_assert(sig[0] == 0x30, "Missing sequence tag, found 0x%X: ", sig[0]);
  /* the length fields, i.e. sig[1], might be longer than 1 byte in the ASN.1, but the
   * values we're after in P384 signatures are always < 127, hence the MSB of sig[1]
   * must be zero
   */
  parse_assert(!(sig[1] & 0x80), "Sequence tag length is no short form, ");
  parse_assert(sig[2] == 0x02, "Missing first integer tag, found 0x%X: ", sig[2]);
  parse_assert(!(sig[3] & 0x80), "Integer tag length is no short form, ");

  memset(r_s_pair, 0, r_s_pair_len);

  start = &sig[4];
  len_to_copy = sig[3];
  if ( (sig[5] & 0x80) && (sig[4] == 0x00) ) {
    len_to_copy--; /* Discard the initial 0x00 */
    start++;
  }
  memcpy(&r_s_pair[r_s_pair_len/2 - len_to_copy], start, len_to_copy);

  if (4 + sig[3] == sig_len) {
    /* This encoding has only one integer, just set the other to zero */
    return true;
  }

  parse_assert(sig[3 + sig[3] + 1] == 0x02, "Missing second integer tag, found 0x%X: ", sig[3 + sig[3] + 1]);
  parse_assert(!(sig[3 + sig[3] + 2] & 0x80), "Integer tag length is no short form, ");

  start = &sig[3 + sig[3] + 3];
  len_to_copy = sig[3 + sig[3] + 2];
  if ( (sig[3 + sig[3] + 4] & 0x80) && (sig[3 + sig[3] + 3] == 0x00) ) {
    len_to_copy--;
    start++;
  }
  memcpy(&r_s_pair[r_s_pair_len - len_to_copy], start, len_to_copy);

  return true;
}

size_t wp_ecdsa_run_test_bin(uint8_t *p_test, size_t bin_size, bool with_key, const uint8_t *key_material, size_t key_material_len, size_t *total_tests)
{
    psa_status_t status = PSA_ERROR_GENERIC_ERROR;

    /* Hardcode key parameters on SECP384R1 curve */
    psa_key_id_t key_id = PSA_KEY_ID_NULL;
    psa_key_type_t key_type = PSA_KEY_TYPE_ECC_PUBLIC_KEY(PSA_ECC_FAMILY_SECP_R1);
    psa_key_attributes_t key_attr = PSA_KEY_ATTRIBUTES_INIT;
    psa_algorithm_t alg = PSA_ALG_ECDSA(PSA_ALG_SHA_384);
    psa_key_bits_t bits = 384;

    /* Holds the signature (r,s) in raw format, i.e. 384 bits each */
    uint8_t r_s_pair[48*2];
    size_t compare_failures = 0;
    *total_tests = 0;

    /* Prepare the key attributes for subsequent imports */
    psa_set_key_usage_flags(&key_attr, PSA_KEY_USAGE_VERIFY_MESSAGE);
    psa_set_key_algorithm(&key_attr, alg);
    psa_set_key_type(&key_attr, key_type);
    psa_set_key_bits(&key_attr, bits);


    if (!with_key) {
        assert(key_material != NULL);
        status = psa_import_key(&key_attr, key_material, key_material_len, &key_id);
        if (status != PSA_SUCCESS) {
            TEST_FAIL("Error importing the secp384r1 public key, status: %d\r\n", status);
        }
    }

    uint8_t *ptr = p_test;
    size_t remaining_size = bin_size;
    while (remaining_size) {
        /* Logic that reads the key if available in the bundle, i.e. len != 0 */
        if (with_key) {
            uint32_t key_len = *((uint32_t *)ptr);
            ptr += sizeof(uint32_t);
            if (key_len != 0) {
                if (key_id != PSA_KEY_ID_NULL) {
                    status = psa_destroy_key(key_id);
                    if (status != PSA_SUCCESS) {
                        TEST_FAIL("Error destroying the key at %p\r\n", (void *)p_test);
                    }
                    key_id = PSA_KEY_ID_NULL;
                }
                const uint8_t *key = ptr;
                ptr += key_len;
                /* Import a new one */
                status = psa_import_key(&key_attr, key, key_len, &key_id);
                if (status != PSA_SUCCESS) {
                    TEST_FAIL("Error importing the secp384r1 public key, status: %d, at %p\r\n", status, (void *)p_test);
                }
            }
        }

        uint32_t msg_len = *((uint32_t *)ptr);
        ptr += sizeof(uint32_t);
        const uint8_t *msg = ptr;
        ptr += msg_len;
        uint32_t sig_len = *((uint32_t *)ptr);
        ptr += sizeof(uint32_t);
        const uint8_t *sig = ptr;
        ptr += sig_len;

        bool valid_signature_asn1 = parse_signature_from_rfc5480_encoding(
                                        sig, sig_len, r_s_pair, sizeof(r_s_pair));
        if (!valid_signature_asn1) {
            TEST_LOG("unexpected signature at %p\r\n", (void *)p_test);
            status = PSA_ERROR_INVALID_SIGNATURE;
        } else {

            status = psa_verify_message(key_id, alg, msg, msg_len, r_s_pair, sizeof(r_s_pair));
        }

        const psa_status_t expected_status = *((psa_status_t *)ptr);
        ptr += sizeof(psa_status_t);

        if (expected_status != status) {
            compare_failures++;
            TEST_LOG("Compare failure at %p, status: %d, expected: %d\r\n",
                (void *)p_test, status, expected_status);
        }
        (*total_tests)++;

        /* Check that the binary blob is not malformed */
        assert((int)remaining_size - (int)((uintptr_t)ptr - (uintptr_t)p_test) >= 0);

        /* Update the remaining size in bytes and the pointer to the next test */
        remaining_size -= (uintptr_t)ptr - (uintptr_t)p_test;
        p_test = ptr;
    }

    return compare_failures;
}

int main()
{
    const size_t wp_size[] = {
        (size_t)__wp_test_payload_0_end - (size_t)__wp_test_payload_0_start,
        (size_t)__wp_test_payload_1_end - (size_t)__wp_test_payload_1_start
    };

    for (int i = 0; i < NUMBER_OF_ELEMENTS_OF(wp_size); i++) {
        TEST_LOG("wp_test_payload_%d.bin of size %ld to be tested\r\n", i, wp_size[i]);
    }

    psa_status_t status = psa_crypto_init();
    if (status != PSA_SUCCESS) {
        TEST_FAIL("Error initialising PSA Crypto\r\n");
    }

    size_t total_tests[2] = {0};
    size_t compare_failures[2] = {0};

    compare_failures[0] = wp_ecdsa_run_test_bin(
        (uint8_t *)__wp_test_payload_0_start, wp_size[0],
        false, secp384r1_pub, sizeof(secp384r1_pub),
        &total_tests[0]);

    compare_failures[1] = wp_ecdsa_run_test_bin(
        (uint8_t *)__wp_test_payload_1_start, wp_size[1],
        true, NULL, 0,
        &total_tests[1]);

    /* Result summary */
    size_t mismatches = 0;
    size_t total_tests_wp = 0;
    for (int i = 0; i < NUMBER_OF_ELEMENTS_OF(wp_size); i++) {
        mismatches += compare_failures[i];
        total_tests_wp += total_tests[i];
        TEST_LOG("RESULT(mismatched/tests): %ld/%ld on wp_test_payload_%d.bin\r\n", compare_failures[i], total_tests[i], i);
    }
    TEST_LOG("RESULT(mismatched/tests): %ld/%ld\r\n", mismatches, total_tests_wp);

    return 0;
}
