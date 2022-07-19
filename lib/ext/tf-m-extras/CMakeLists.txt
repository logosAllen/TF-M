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

set(REPO_URL "https://git.trustedfirmware.org/TF-M/tf-m-extras.git")
if ("${TFM_EXTRAS_REPO_PATH}" STREQUAL "DOWNLOAD")
    FetchContent_Declare(tf-m-extras
        URL ${REPO_URL}
        GIT_TAG ${TFM_EXTRAS_REPO_VERSION}
        GIT_SHALLOW FALSE
        GIT_PROGRESS TRUE
        DOWNLOAD_DIR "${CMAKE_CURRENT_BINARY_DIR}-src"
        DOWNLOAD_COMMAND git init
            COMMAND git remote add -f origin ${REPO_URL}
            COMMAND git config core.sparseCheckout true
            COMMAND touch .git/info/sparse-checkout
            COMMAND echo "partitions/measured_boot" >> .git/info/sparse-checkout
            COMMAND git pull origin master
    )

    FetchContent_GetProperties(tf-m-extras)
    if(NOT tfm_extras_repo_POPULATED)
        FetchContent_Populate(tf-m-extras)
        set(TFM_EXTRAS_REPO_PATH "${CMAKE_CURRENT_BINARY_DIR}-src" CACHE PATH "Path to TFM-EXTRAS repo (or DOWNLOAD to fetch automatically" FORCE)
    endif()
endif()
