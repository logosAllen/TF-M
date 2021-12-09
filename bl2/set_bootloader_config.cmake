#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(TFM_CODE_SHARING)
    return()
endif()

# Platform build control
set(BL_BUILD ON)

set(CONFIG_PATH ${TFM_ROOT_SOURCE_DIR}/config)
set(PLATFORM_DIR ${TFM_ROOT_SOURCE_DIR}/platform/ext/target)

# The Configuration sequence is captured in the documentation, in
# docs/getting_started/tfm_build_instructions.rst under Cmake Configuration. If
# the sequence is updated here the docs must also be updated.

include(${CONFIG_PATH}/tfm_platform.cmake)

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS "${PLATFORM_DIR}/${TFM_PLATFORM}/preload.cmake")
    Message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
else()
    include(${PLATFORM_DIR}/${TFM_PLATFORM}/preload.cmake)
endif()

include(${CONFIG_PATH}/module_set_common_config.cmake)

# Load bl1 config
if (BL1 AND PLATFORM_DEFAULT_BL1)
    include(${TFM_ROOT_SOURCE_DIR}/bl1/config/bl1_config_default.cmake)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/mcuboot_default_config.cmake)

# Load defaults, setting options not already set
include(${CONFIG_PATH}/config_default.cmake)
