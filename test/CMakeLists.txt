#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.7)

add_library(tfm_ns_tests INTERFACE)
add_library(tfm_s_tests  INTERFACE)
add_library(tfm_test_framework STATIC EXCLUDE_FROM_ALL)

add_subdirectory(suites/attestation)
add_subdirectory(suites/audit)
add_subdirectory(suites/core)
add_subdirectory(suites/crypto)
add_subdirectory(suites/its)
add_subdirectory(suites/qcbor)
add_subdirectory(suites/ps)
add_subdirectory(suites/t_cose)
add_subdirectory(suites/platform)
if(TFM_PSA_API)
    add_subdirectory(suites/ipc)
endif()
# if(TFM_MULTI_CORE_TOPOLOGY)
#     add_subdirectory(suites/multi_core)
# endif()

add_subdirectory(test_services)

target_sources(tfm_test_framework
    PRIVATE
        framework/test_framework.c
        framework/test_framework_helpers.c
        framework/test_framework_integ_test_helper.c
)

target_include_directories(tfm_test_framework
    PUBLIC
        framework
)

target_link_libraries(tfm_test_framework
    PUBLIC
        psa_printf_api
        psa_interface
        platform_ns
)

target_sources(tfm_ns_tests
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/framework/non_secure_suites.c
)

target_link_libraries(tfm_ns_tests
    INTERFACE
        tfm_test_framework
        tfm_partition_defs
)

target_compile_definitions(tfm_ns_tests
    INTERFACE
        $<$<BOOL:${SYMMETRIC_INITIAL_ATTESTATION}>:SYMMETRIC_INITIAL_ATTESTATION>
)

####################### Secure #################################################

target_sources(tfm_s_tests
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/framework/secure_suites.c
)

target_link_libraries(tfm_s_tests
    INTERFACE
        tfm_test_framework
        tfm_partition_defs
        tfm_spm
)
