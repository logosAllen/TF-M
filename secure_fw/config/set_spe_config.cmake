#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Control platform build
set(SPE_BUILD ON)

set(CONFIG_PATH ${TFM_ROOT_SOURCE_DIR}/config)
set(PLATFORM_DIR ${TFM_ROOT_SOURCE_DIR}/platform/ext/target)

if(TFM_SYSTEM_DSP)
    message(FATAL_ERROR "Hardware DSP is currently not supported in TF-M")
endif()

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

# Include coprocessor configs
include(${CONFIG_PATH}/cp_config_default.cmake)

# Load PSA config, setting options not already set
if (TEST_PSA_API)
    include(${CONFIG_PATH}/tests/config_test_psa_api.cmake)
endif()

# Load bl1 config
if (BL1 AND PLATFORM_DEFAULT_BL1)
    include(${TFM_ROOT_SOURCE_DIR}/bl1/config/bl1_config_default.cmake)
endif()

if (NOT DEFINED BL2 OR BL2)
    include(${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot/mcuboot_default_config.cmake)
endif()

# Load defaults, setting options not already set
include(${CONFIG_PATH}/config_default.cmake)

# Load TF-M regression test suites setting
if (TFM_NS_REG_TEST OR TFM_S_REG_TEST)
    include(${TFM_TEST_PATH}/config/set_config.cmake)
endif()

# Set secure log configs
# It also depends on regression test config
include(${CMAKE_CURRENT_LIST_DIR}/tfm_secure_log.cmake)
