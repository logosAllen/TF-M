#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0079 NEW)

####################### Non Secure #############################################

add_library(tfm_test_suite_platform_ns STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_platform_ns
    PRIVATE
        ./platform_tests_common.c
        ./non_secure/platform_ns_interface_testsuite.c
)

target_include_directories(tfm_test_suite_platform_ns
    PUBLIC
        ./non_secure
    PRIVATE
        .
)

target_link_libraries(tfm_test_suite_platform_ns
    PRIVATE
        tfm_test_framework
)

target_link_libraries(tfm_ns_tests
    INTERFACE
        tfm_test_suite_platform_ns
)

####################### Secure #################################################

add_library(tfm_test_suite_platform_s STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_test_suite_platform_s
    PRIVATE
        ./platform_tests_common.c
        ./secure/platform_s_interface_testsuite.c
)

target_include_directories(tfm_test_suite_platform_s
    PUBLIC
        ./secure
    PRIVATE
        .
)

target_link_libraries(tfm_test_suite_platform_s
    PRIVATE
        tfm_test_framework
)

target_link_libraries(tfm_s_tests
    INTERFACE
        tfm_test_suite_platform_s
)
