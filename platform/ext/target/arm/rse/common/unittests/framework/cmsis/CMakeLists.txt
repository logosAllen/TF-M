#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(FETCHCONTENT_QUIET FALSE)

# Default configuration of CMSIS repository
set(CMSIS_PATH     "DOWNLOAD"       CACHE PATH      "Path to CMSIS (or DOWNLOAD to fetch automatically")
set(CMSIS_TAG      "v6.0.0"         CACHE STRING    "The version of cmsis to use")

fetch_remote_library(
    LIB_NAME                cmsis
    LIB_SOURCE_PATH_VAR     CMSIS_PATH
    LIB_PATCH_DIR           ${CMAKE_CURRENT_LIST_DIR}
    LIB_BASE_DIR            ${CMAKE_BINARY_DIR}/unittests
    FETCH_CONTENT_ARGS
        GIT_REPOSITORY      https://github.com/ARM-software/CMSIS_6.git
        GIT_TAG             ${CMSIS_TAG}
        GIT_PROGRESS        TRUE
)

add_library(cmsis INTERFACE)

target_compile_definitions(cmsis
    INTERFACE
        __ARM_ARCH_PROFILE='M'
)

set_target_properties(cmsis
    PROPERTIES
        EXCLUDE_FROM_ALL TRUE
)

target_include_directories(cmsis
    INTERFACE
        $<BUILD_INTERFACE:${CMSIS_PATH}/CMSIS/Core/Include>
        $<BUILD_INTERFACE:${CMSIS_PATH}/CMSIS/Core/Include/m-profile>
)
