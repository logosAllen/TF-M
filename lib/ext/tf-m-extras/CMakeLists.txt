#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(FetchContent)
set(FETCHCONTENT_QUIET FALSE)

if(${CMAKE_VERSION} VERSION_GREATER_EQUAL "3.16.0")
    cmake_policy(SET CMP0097 NEW)
endif()

if ("${TFM_EXTRAS_REPO_PATH}" STREQUAL "DOWNLOAD")
    FetchContent_Declare(tf-m-extras
        GIT_REPOSITORY https://git.trustedfirmware.org/TF-M/tf-m-extras.git
        GIT_TAG ${TFM_EXTRAS_REPO_VERSION}
        GIT_SHALLOW FALSE
        GIT_PROGRESS TRUE
    )

    FetchContent_GetProperties(tf-m-extras)
    if(NOT tfm_extras_repo_POPULATED)
        FetchContent_Populate(tf-m-extras)
        set(TFM_EXTRAS_REPO_PATH "${CMAKE_CURRENT_BINARY_DIR}-src" CACHE PATH "Path to TFM-EXTRAS repo (or DOWNLOAD to fetch automatically" FORCE)
    endif()
endif()
