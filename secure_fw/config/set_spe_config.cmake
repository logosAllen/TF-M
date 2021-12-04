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

# Load extra config
if (TFM_EXTRA_CONFIG_PATH)
    include(${TFM_EXTRA_CONFIG_PATH})
endif()

# Load PSA config, setting options not already set
if (TEST_PSA_API)
    include(${CONFIG_PATH}/tests/config_test_psa_api.cmake)
endif()

# Load build type config, setting options not already set
string(TOLOWER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_LOWERCASE)
if (EXISTS ${CMAKE_CURRENT_LIST_DIR}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
    include(${CMAKE_CURRENT_LIST_DIR}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
endif()

# Parse tf-m-tests config prior to platform specific config.cmake
# Some platforms select different configuration according when regression tests
# are enabled.
include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/pre_parse.cmake)

# Load platform config, setting options not already set
if (EXISTS ${PLATFORM_DIR}/${TFM_PLATFORM}/config.cmake)
    include(${PLATFORM_DIR}/${TFM_PLATFORM}/config.cmake)
endif()

# Load accelerator config, setting options not already set
if (CRYPTO_HW_ACCELERATOR)
    if (EXISTS ${TFM_ROOT_SOURCE_DIR}/platform/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
        include(${TFM_ROOT_SOURCE_DIR}/platform/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
    endif()
endif()

# Load profile config, setting options not already set
if (TFM_PROFILE)
    include(${CONFIG_PATH}/profile/${TFM_PROFILE}.cmake)
endif()

# Load TF-M model specific default config
if (TFM_LIB_MODEL)
    include(${CONFIG_PATH}/tfm_library_config_default.cmake)
elseif (CONFIG_TFM_SPM_BACKEND STREQUAL "SFN")
    include(${CONFIG_PATH}/tfm_sfn_config_default.cmake)
else() #The default backend is IPC
    include(${CONFIG_PATH}/tfm_ipc_config_default.cmake)
endif()

# Load bl1 config
if (BL1 AND PLATFORM_DEFAULT_BL1)
    include(${TFM_ROOT_SOURCE_DIR}/bl1/config/bl1_config_default.cmake)
endif()

if (NOT DEFINED BL2 OR BL2)
    include(${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot/mcuboot_default_config.cmake)
endif()

# Include coprocessor configs
include(${CONFIG_PATH}/cp_config_default.cmake)

# Top-level configuration
include(${CONFIG_PATH}/top_level_config_default.cmake)

# Load defaults, setting options not already set
include(${CONFIG_PATH}/config_default.cmake)

# Load TF-M regression test suites setting
if (TFM_NS_REG_TEST OR TFM_S_REG_TEST)
    include(${TFM_TEST_PATH}/config/set_config.cmake)
endif()

include(${CONFIG_PATH}/tfm_build_log_config.cmake)

# Set secure log configs
# It also depends on regression test config
include(${CMAKE_CURRENT_LIST_DIR}/tfm_secure_log.cmake)

# Include shared repo paths
if(EXISTS ${SHARED_REPO_PATH_FILE})
    include(${SHARED_REPO_PATH_FILE})
endif()

if(BL2 OR BL1)
    set(BL_BUILD ON)
endif()
