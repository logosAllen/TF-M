#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Set top-level configurations.
# Those top-level configurations determine whether a particular shared external dependency
# shall be downloaded, such as tf-m-tests, mbed TLS and PSA Arch test.

# The default build type is MinSizeRel. If debug symbols are needed then
# -DCMAKE_BUILD_TYPE=debug should be used (likewise with other build types)
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "MinSizeRel" CACHE STRING "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]" FORCE)
endif()

if (TFM_LIB_MODEL)
    message(FATAL_ERROR "Library Model is deprecated, please DO NOT use TFM_LIB_MODEL anymore."
                        "SFN model is a replacement for Library Model. You can use -DCONFIG_TFM_SPM_BACKEND=SFN to select SFN model.")
endif()

############################### Compiler configuration #########################

if(NOT ${CMAKE_GENERATOR} STREQUAL "Unix Makefiles" AND
   NOT ${CMAKE_GENERATOR} STREQUAL "Ninja")
    Message(FATAL_ERROR "Unsupported generator ${CMAKE_GENERATOR}. Hint: Try -G\"Unix Makefiles\"")
endif()

############################## Collect args ####################################

set(CMD_LINE_CONFIGS "")
collect_build_cmd_args(CMD_LINE_CONFIGS)

########################### Top-level configurations ############################

# Load extra config
if (TFM_EXTRA_CONFIG_PATH)
    include(${TFM_EXTRA_CONFIG_PATH})
endif()

# Configure TFM_PLATFORM
include(${CMAKE_CURRENT_LIST_DIR}/tfm_platform.cmake)

# Load platform config, setting options not already set
if (EXISTS ${TARGET_PLATFORM_PATH}/config.cmake)
    include(${TARGET_PLATFORM_PATH}/config.cmake)
endif()

include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/reg_parse.cmake)

# Load top-level default settings
include(${CMAKE_CURRENT_LIST_DIR}/top_level_config_default.cmake)

# Build bootloaders and TF-M together when TFM_CODE_SHARING is enabled.
# Override BUILD_BOOTLOADER_INDEPENDENT in the top-level configuration to make it take effect
# before calling ExternalProject_Add()
if(TFM_CODE_SHARING)
    set(BUILD_BOOTLOADER_INDEPENDENT    OFF    CACHE BOOL    "Build bootloaders (BL1/BL2) independently from TF-M build" FORCE)
endif()
list(APPEND TFM_BUILD_CONFIGS "-DBUILD_BOOTLOADER_INDEPENDENT:PATH=${BUILD_BOOTLOADER_INDEPENDENT}")

############################# External dependencies ############################

# If SHARED_REPO_PATH_FILE already exists, save it as an old version.
# Create a new one for this build
if(EXISTS ${SHARED_REPO_PATH_FILE})
    file(RENAME ${SHARED_REPO_PATH_FILE} "${SHARED_REPO_PATH_FILE}.old")
endif()
file(TOUCH ${SHARED_REPO_PATH_FILE})

include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/reg_parse.cmake)

# Fetch tf-m-tests repo in advanced if it is required to be downloaded.
# Otherwise it is difficult for top-level project to be aware of the tf-m-tests source directory.
include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/fetch_repo.cmake)

################ Prepare the configs passed to external projects ###############

list(APPEND TFM_BUILD_CONFIGS "-DTFM_ROOT_SOURCE_DIR:PATH=${TFM_ROOT_SOURCE_DIR}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_ROOT_BINARY_DIR:PATH=${TFM_ROOT_BINARY_DIR}")
list(APPEND TFM_BUILD_CONFIGS "-DSHARED_REPO_PATH_FILE:PATH=${SHARED_REPO_PATH_FILE}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_REPO_PATH:PATH=${TFM_TEST_REPO_PATH}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_PATH:PATH=${TFM_TEST_PATH}")
list(APPEND TFM_BUILD_CONFIGS ${CMD_LINE_CONFIGS})
