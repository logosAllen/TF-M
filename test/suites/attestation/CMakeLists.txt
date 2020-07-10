#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0079 NEW)

####################### Non Secure #############################################

add_library(tfm_test_suite_attestation_ns STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_attestation_ns
    PRIVATE
        attest_public_key.c
        attest_token_decode.c
        attest_token_test.c
        attest_token_decode_common.c
        attest_symmetric_iat_decode.c
        non_secure/attestation_ns_interface_testsuite.c
)

target_include_directories(tfm_test_suite_attestation_ns
    PUBLIC
        non_secure
)

target_compile_definitions(tfm_test_suite_attestation_ns
    PRIVATE
        DOMAIN_NS=1
)

target_link_libraries(tfm_test_suite_attestation_ns
    PRIVATE
        tfm_qcbor
        tfm_t_cose
        tfm_test_framework
        #TODO I'm not sure this should _really_ be linked here
        tfm_attestation_defs
        tfm_boot_status
)

target_link_libraries(tfm_ns_tests
    INTERFACE
        tfm_test_suite_attestation_ns
)

####################### Secure #################################################

add_library(tfm_test_suite_attestation_s STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_attestation_s
    PRIVATE
        attest_public_key.c
        attest_token_decode.c
        attest_token_test.c
        attest_token_decode_common.c
        $<$<BOOL:${TFM_SYMMETRIC_INITIAL_ATTESTATION}>:attest_symmetric_iat_decode.c>
        secure/attestation_s_interface_testsuite.c
)

target_include_directories(tfm_test_suite_attestation_s
    PUBLIC
        secure
)

target_link_libraries(tfm_test_suite_attestation_s
    PRIVATE
        tfm_qcbor
        tfm_t_cose
        tfm_test_framework
        tfm_partition_attestation
        tfm_boot_status
        tfm_partition_crypto
)

target_link_libraries(tfm_s_tests
    INTERFACE
        tfm_test_suite_attestation_s
)
