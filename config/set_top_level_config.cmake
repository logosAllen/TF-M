#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Set top-level configurations.
# Those top-level configurations determine whether a particular shared external dependency
# shall be downloaded, such as tf-m-tests, mbed TLS and PSA Arch test.

# Load extra config
if (TFM_EXTRA_CONFIG_PATH)
    include(${TFM_EXTRA_CONFIG_PATH})
endif()

# Configure TFM_PLATFORM
include(${CMAKE_CURRENT_LIST_DIR}/tfm_platform.cmake)

# Parse tf-m-tests config prior to platform specific config.cmake
# Some platforms select different configuration according when regression tests
# are enabled.
include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/pre_parse.cmake)

# Load platform config, setting options not already set
if (EXISTS ${TFM_ROOT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
    include(${TFM_ROOT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
endif()

# Load top-level default settings
include(${CMAKE_CURRENT_LIST_DIR}/top_level_config_default.cmake)
