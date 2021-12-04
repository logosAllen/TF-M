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
    include(${TARGET_PLATFORM_PATH}/config.cmake OPTIONAL)
    # Parse test flags to decide if tf-m-test shall be downloaded
    include(${TFM_SOURCE_DIR}/lib/ext/tf-m-tests/reg_parse.cmake)
endif()

# Load top-level default settings
include(${CMAKE_CURRENT_LIST_DIR}/root_config_default.cmake)

############################# External dependencies ############################

set(SHARED_REPO_PATH_FILE    ${TFM_BINARY_DIR}/shared_repo_path.cmake)
# If SHARED_REPO_PATH_FILE already exists, remove it.
file(REMOVE ${SHARED_REPO_PATH_FILE})
# Create a clean file
file(TOUCH ${SHARED_REPO_PATH_FILE})
list(APPEND TFM_BUILD_CONFIGS "-DSHARED_REPO_PATH_FILE:FILEPATH=${SHARED_REPO_PATH_FILE}")

# Fetch tf-m-tests repo in advanced if it is required to be downloaded.
# Otherwise it is difficult for root build project to be aware of the tf-m-tests source directory.
include(${TFM_SOURCE_DIR}/lib/ext/tf-m-tests/fetch_repo.cmake)

################ Prepare the configs passed to external projects ###############

list(APPEND TFM_BUILD_CONFIGS "-DTFM_SOURCE_DIR:PATH=${TFM_SOURCE_DIR}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_BINARY_DIR:PATH=${TFM_BINARY_DIR}")
if (BL2)
    list(APPEND TFM_BUILD_CONFIGS "-DBL2_INSTALL_PATH:PATH=${TFM_BINARY_DIR}/bl2/install")
endif()
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_REPO_PATH:PATH=${TFM_TEST_REPO_PATH}")
list(APPEND TFM_BUILD_CONFIGS "-DTFM_TEST_PATH:PATH=${TFM_TEST_PATH}")
