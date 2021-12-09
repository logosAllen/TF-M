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

include(${CONFIG_PATH}/tfm_platform.cmake)

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS ${TARGET_PLATFORM_PATH}/preload.cmake)
    Message(FATAL_ERROR "preload.cmake is not found in ${TARGET_PLATFORM_PATH}")
else()
    include(${TARGET_PLATFORM_PATH}/preload.cmake)
endif()

if(USE_KCONFIG_TOOL)
    include(${CONFIG_PATH}/kconfig_post_config.cmake)
else()
    include(${CONFIG_PATH}/set_config.cmake)

    # Load TF-M regression test suites setting
    if(TFM_NS_REG_TEST OR TFM_S_REG_TEST)
        include(${TFM_TEST_PATH}/config/set_config.cmake)
    endif()
endif()

include(${CONFIG_PATH}/post_config.cmake)

# Set secure log configs
# It also depends on regression test config.
include(${CMAKE_CURRENT_LIST_DIR}/tfm_secure_log.cmake)
