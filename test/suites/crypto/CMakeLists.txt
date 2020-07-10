#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0079 NEW)

####################### Non Secure #############################################

add_library(tfm_test_suite_crypto_ns STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_crypto_ns
    PRIVATE
        ./crypto_tests_common.c
        ./non_secure/crypto_ns_interface_testsuite.c
)

target_include_directories(tfm_test_suite_crypto_ns
    PUBLIC
        ./non_secure
)

target_link_libraries(tfm_test_suite_crypto_ns
    PRIVATE
        tfm_test_framework
)

target_link_libraries(tfm_ns_tests
    INTERFACE
        tfm_test_suite_crypto_ns
)

#TODO options
set(TFM_CRYPTO_TEST_ALG_CBC ON)
set(TFM_CRYPTO_TEST_ALG_CCM ON)
set(TFM_CRYPTO_TEST_ALG_CFB ON)
set(TFM_CRYPTO_TEST_ALG_CTR ON)
set(TFM_CRYPTO_TEST_ALG_GCM ON)
set(TFM_CRYPTO_TEST_ALG_SHA_512 ON)
set(TFM_CRYPTO_TEST_HKDF ON)

target_compile_definitions(tfm_test_suite_crypto_ns
    PRIVATE
        DOMAIN_NS=1
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CBC}>:TFM_CRYPTO_TEST_ALG_CBC>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CCM}>:TFM_CRYPTO_TEST_ALG_CCM>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CFB}>:TFM_CRYPTO_TEST_ALG_CFB>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CTR}>:TFM_CRYPTO_TEST_ALG_CTR>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_GCM}>:TFM_CRYPTO_TEST_ALG_GCM>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_SHA_512}>:TFM_CRYPTO_TEST_ALG_SHA_512>
        $<$<BOOL:${TFM_CRYPTO_TEST_HKDF}>:TFM_CRYPTO_TEST_HKDF>
)

####################### Secure #################################################

add_library(tfm_test_suite_crypto_s STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_crypto_s
    PRIVATE
        ./crypto_tests_common.c
        ./secure/crypto_sec_interface_testsuite.c
)

target_include_directories(tfm_test_suite_crypto_s
    PUBLIC
        ./secure
)

target_link_libraries(tfm_test_suite_crypto_s
    PRIVATE
        tfm_test_framework
        tfm_partition_secure_client_2
        tfm_spm
)

target_link_libraries(tfm_s_tests
    INTERFACE
        tfm_test_suite_crypto_s
)

#TODO options
set(TFM_CRYPTO_TEST_ALG_CBC ON)
set(TFM_CRYPTO_TEST_ALG_CCM ON)
set(TFM_CRYPTO_TEST_ALG_CFB ON)
set(TFM_CRYPTO_TEST_ALG_CTR ON)
set(TFM_CRYPTO_TEST_ALG_GCM ON)
set(TFM_CRYPTO_TEST_ALG_SHA_512 ON)
set(TFM_CRYPTO_TEST_HKDF ON)

target_compile_definitions(tfm_test_suite_crypto_s
    PRIVATE
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CBC}>:TFM_CRYPTO_TEST_ALG_CBC>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CCM}>:TFM_CRYPTO_TEST_ALG_CCM>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CFB}>:TFM_CRYPTO_TEST_ALG_CFB>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_CTR}>:TFM_CRYPTO_TEST_ALG_CTR>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_GCM}>:TFM_CRYPTO_TEST_ALG_GCM>
        $<$<BOOL:${TFM_CRYPTO_TEST_ALG_SHA_512}>:TFM_CRYPTO_TEST_ALG_SHA_512>
        $<$<BOOL:${TFM_CRYPTO_TEST_HKDF}>:TFM_CRYPTO_TEST_HKDF>
)

