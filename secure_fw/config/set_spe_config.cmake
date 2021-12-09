#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Control platform build
set(S_BUILD ON)
if(BL2 AND NOT BUILD_BOOTLOADER_INDEPENDENT)
    set(BL_BUILD ON)
endif()

set(CONFIG_PATH ${TFM_ROOT_SOURCE_DIR}/config)

# Include shared repo paths
if(EXISTS ${SHARED_REPO_PATH_FILE})
    include(${SHARED_REPO_PATH_FILE})
endif()

# Load extra config
if (TFM_EXTRA_CONFIG_PATH)
    include(${TFM_EXTRA_CONFIG_PATH})
endif()

include(${CONFIG_PATH}/tfm_platform.cmake)

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS ${TARGET_PLATFORM_PATH}/preload.cmake)
    Message(FATAL_ERROR "preload.cmake is not found in ${TARGET_PLATFORM_PATH}")
else()
    include(${TARGET_PLATFORM_PATH}/preload.cmake)
endif()

include(${CONFIG_PATH}/set_config.cmake)

# Set secure log configs
# It also depends on regression test config.
include(${CMAKE_CURRENT_LIST_DIR}/tfm_secure_log.cmake)
