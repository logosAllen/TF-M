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

# Set tf-m-extras repo config
include(${CMAKE_SOURCE_DIR}/lib/ext/tf-m-extras/repo_config_default.cmake)

set(FETCHCONTENT_BASE_DIR ${CMAKE_BINARY_DIR}/lib/ext CACHE STRING "" FORCE)

if ("${TFM_EXTRAS_SOURCE_PATH}" STREQUAL "DOWNLOAD")
    FetchContent_Declare(tfm_extras_repo
        GIT_REPOSITORY https://git.trustedfirmware.org/TF-M/tf-m-extras.git
        GIT_TAG ${TFM_EXTRAS_REPO_VERSION}
        GIT_SHALLOW FALSE
        GIT_PROGRESS TRUE
    )

    FetchContent_GetProperties(tfm_extras_repo)
    if(NOT tfm_extras_repo_POPULATED)
        FetchContent_Populate(tfm_extras_repo)
        set(TFM_EXTRAS_SOURCE_PATH ${tfm_extras_repo_SOURCE_DIR} CACHE PATH "Path to TFM-EXTRAS repo (or DOWNLOAD to fetch automatically" FORCE)
    endif()
endif()
