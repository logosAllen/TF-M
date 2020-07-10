#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_library(tfm_test_suite_multi_core STATIC)

target_sources(tfm_test_suite_multi_core
    PRIVATE
        non_secure/multi_core_ns_interface_testsuite.c
)

target_include_directories(tfm_test_suite_multi_core
    PUBLIC
        non_secure
)

target_link_libraries(tfm_test_suite_multi_core
    PRIVATE
        tfm_test_framework
)
