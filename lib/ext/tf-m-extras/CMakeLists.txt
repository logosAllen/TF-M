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

if ("${TFM_EXTRAS_REPO_PATH}" STREQUAL "DOWNLOAD")
    FetchContent_Declare(tfm_extras_repo
        GIT_REPOSITORY https://git.trustedfirmware.org/TF-M/tf-m-extras.git
        GIT_TAG ${TFM_EXTRAS_REPO_VERSION}
        GIT_SHALLOW FALSE
        GIT_PROGRESS TRUE
    )

    FetchContent_GetProperties(tfm_extras_repo)
    if(NOT tfm_extras_repo_POPULATED)
        FetchContent_Populate(tfm_extras_repo)
        set(TFM_EXTRAS_REPO_PATH ${tfm_extras_repo_SOURCE_DIR} CACHE PATH "Path to TFM-EXTRAS repo (or DOWNLOAD to fetch automatically" FORCE)
    endif()
endif()

# Append manifest list and path for measured boot partition if enabled for the corresponding platform.
if (TFM_PARTITION_MEASURED_BOOT)
    set(MEASURED_BOOT_PARTITION_DIR "measured_boot")
    set(MEASURED_BOOT_SOURCE_PATH ${TFM_EXTRAS_REPO_PATH}/partitions/${MEASURED_BOOT_PARTITION_DIR} CACHE PATH "Path to TFM Extra Measured Boot partition" FORCE)

    # Only add measured boot partition manifest file and path if not already provided as input
    if(NOT "${TFM_EXTRA_MANIFEST_LIST_FILES}" MATCHES "${MEASURED_BOOT_PARTITION_DIR}")
        list(APPEND TEMP_EXTRA_MANIFEST_LIST_FILES ${TEMP_EXTRA_MANIFEST_LIST_FILES} ${MEASURED_BOOT_SOURCE_PATH}/measured_boot_manifest_list.yaml)
    endif()

    if(NOT "${TFM_EXTRA_PARTITION_PATHS}" MATCHES "${MEASURED_BOOT_PARTITION_DIR}")
        list(APPEND TEMP_EXTRA_PARTITION_PATHS ${TEMP_EXTRA_PARTITION_PATHS} ${MEASURED_BOOT_SOURCE_PATH})
    endif()
endif()

set(TFM_EXTRA_MANIFEST_LIST_FILES_INT  ${TEMP_EXTRA_MANIFEST_LIST_FILES}  CACHE INTERNAL  "Extra manifest list file(s), used to list extra Secure Partition manifests.")
set(TFM_EXTRA_PARTITION_PATHS_INT      ${TEMP_EXTRA_PARTITION_PATHS}      CACHE INTERNAL  "List of extra Secure Partitions directories. An extra Secure Parition folder contains source code, CMakeLists.txt and manifest files.")
