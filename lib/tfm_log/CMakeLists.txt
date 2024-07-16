#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.21)

add_library(tfm_log_headers INTERFACE)
add_library(tfm_log STATIC)

target_sources(tfm_log
    PRIVATE
        src/tfm_log.c
)

target_include_directories(tfm_log_headers
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
)

target_link_libraries(tfm_log
    PUBLIC
        tfm_log_headers
        platform_common_interface
)
