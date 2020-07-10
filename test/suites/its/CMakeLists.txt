#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0079 NEW)

####################### Non Secure #############################################

add_library(tfm_test_suite_its_ns STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_its_ns
    PRIVATE
        its_tests_common.c
        non_secure/psa_its_ns_interface_testsuite.c
)

target_include_directories(tfm_test_suite_its_ns
    PUBLIC
        non_secure
)

target_compile_definitions(tfm_test_suite_its_ns
    PRIVATE
        DOMAIN_NS=1
)

target_link_libraries(tfm_test_suite_its_ns
    PRIVATE
        tfm_test_framework
        CMSIS_5_tfm_ns
        platform_region_defs
)

target_link_libraries(tfm_ns_tests
    INTERFACE
        tfm_test_suite_its_ns
)

####################### Secure #################################################

add_library(tfm_test_suite_its_s STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_its_s
    PRIVATE
        its_tests_common.c
        secure/psa_its_s_interface_testsuite.c
        secure/psa_its_s_reliability_testsuite.c
)

target_include_directories(tfm_test_suite_its_s
    PUBLIC
        secure
)

target_link_libraries(tfm_test_suite_its_s
    PRIVATE
        tfm_test_framework
        platform_region_defs
        tfm_partition_secure_client_2
        tfm_spm
)

target_link_libraries(tfm_s_tests
    INTERFACE
        tfm_test_suite_its_s
)
