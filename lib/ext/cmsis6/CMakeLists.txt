#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)

# Default configuration of CMSIS6 repository
set(CMSIS6_PATH     "DOWNLOAD"  CACHE PATH      "Path to cmsis6 (or DOWNLOAD to fetch automatically")
set(CMSIS6_TAG      "v6.0.0"    CACHE STRING    "The version of cmsis6 to use")

fetch_remote_library(
    LIB_NAME                cmsis6
    LIB_SOURCE_PATH_VAR     CMSIS6_PATH
    LIB_PATCH_DIR           ${CMAKE_CURRENT_LIST_DIR}
    LIB_BASE_DIR            "${CMAKE_BINARY_DIR}/lib/ext"
    FETCH_CONTENT_ARGS
        GIT_REPOSITORY      https://github.com/ARM-software/CMSIS_6.git
        GIT_TAG             ${CMSIS6_TAG}
        GIT_PROGRESS        TRUE
)

add_library(cmsis6 INTERFACE)

set_target_properties(cmsis6 PROPERTIES EXCLUDE_FROM_ALL TRUE)

target_include_directories(cmsis6
    INTERFACE
    $<BUILD_INTERFACE:${CMSIS6_PATH}/CMSIS/Core/Include>
    $<BUILD_INTERFACE:${CMSIS6_PATH}/CMSIS/Core/Include/m-profile>
)
