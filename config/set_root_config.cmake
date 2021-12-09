#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Set root build project configurations.
# Those root level configurations determine whether a particular shared external dependency
# shall be downloaded, such as tf-m-tests, mbed TLS and PSA Arch test.

############################## Collect args ####################################

collect_build_cmd_args(CMD_LINE_CONFIGS)
list(APPEND TFM_BUILD_CONFIGS ${CMD_LINE_CONFIGS})

########################### Top-level configurations ############################

include(${CMAKE_CURRENT_LIST_DIR}/pre_config.cmake)

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS ${TARGET_PLATFORM_PATH}/preload.cmake)
    Message(FATAL_ERROR "preload.cmake is not found in ${TFM_PLATFORM}")
else()
    include(${TARGET_PLATFORM_PATH}/preload.cmake)
endif()

if(USE_KCONFIG_TOOL)
    include(${CMAKE_CURRENT_LIST_DIR}/kconfig.cmake)
else()
    # Load platform config, setting options not already set
    if(EXISTS ${TARGET_PLATFORM_PATH}/config.cmake)
        include(${TARGET_PLATFORM_PATH}/config.cmake)
    endif()
endif()

# Kconfig doesn't fully support regression test configuration. Rely on reg_parse.cmake to
# setup the basic regression flags.
include(${TFM_SOURCE_DIR}/lib/ext/tf-m-tests/reg_parse.cmake)
# Load top-level default settings
include(${CMAKE_CURRENT_LIST_DIR}/root_config_default.cmake)

# Build bootloaders and TF-M together when TFM_CODE_SHARING is enabled.
# Override BUILD_BOOTLOADER_INDEPENDENT in the top-level configuration to make it take effect
# before calling ExternalProject_Add()
if(TFM_CODE_SHARING)
    set(BUILD_BOOTLOADER_INDEPENDENT    OFF    CACHE BOOL    "Build bootloaders (BL1/BL2) independently from TF-M build")
endif()
list(APPEND TFM_BUILD_CONFIGS "-DBUILD_BOOTLOADER_INDEPENDENT:BOOL=${BUILD_BOOTLOADER_INDEPENDENT}")

############################# External dependencies ############################

set(SHARED_REPO_PATH_FILE    ${TFM_BINARY_DIR}/shared_repo_path.cmake)
# If SHARED_REPO_PATH_FILE already exists, save it as an old version.
# Create a new one for this build
if(EXISTS ${SHARED_REPO_PATH_FILE})
    file(RENAME ${SHARED_REPO_PATH_FILE} "${SHARED_REPO_PATH_FILE}.old")
endif()
file(TOUCH ${SHARED_REPO_PATH_FILE})
list(APPEND TFM_BUILD_CONFIGS "-DSHARED_REPO_PATH_FILE:FILEPATH=${SHARED_REPO_PATH_FILE}")

# Fetch tf-m-tests repo in advanced if it is required to be downloaded.
# Otherwise it is difficult for root build project to be aware of the tf-m-tests source directory.
include(${TFM_SOURCE_DIR}/lib/ext/tf-m-tests/fetch_repo.cmake)

################ Prepare the configs passed to external projects ###############

list(APPEND TFM_BUILD_CONFIGS "-DTFM_SOURCE_DIR:PATH=${TFM_SOURCE_DIR}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_BINARY_DIR:PATH=${TFM_BINARY_DIR}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_REPO_PATH:PATH=${TFM_TEST_REPO_PATH}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_PATH:PATH=${TFM_TEST_PATH}")
