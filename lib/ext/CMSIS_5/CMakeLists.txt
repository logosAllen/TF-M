#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(FetchContent)
cmake_policy(SET CMP0097 NEW)
set(FETCHCONTENT_QUIET FALSE)

if (${CMSIS_5_PATH} STREQUAL "DOWNLOAD")
    FetchContent_Declare(cmsis_5
        GIT_REPOSITORY https://git.trustedfirmware.org/TF-M/tf-m-tests.git
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
    )

    FetchContent_GetProperties(cmsis_5)
    if(NOT cmsis_5_POPULATED)
        FetchContent_Populate(cmsis_5)
        set(CMSIS_5_PATH ${cmsis_5_SOURCE_DIR} CACHE PATH "Path to CMSIS_5 (or DOWNLOAD to get automatically" FORCE)
    endif()
endif()
