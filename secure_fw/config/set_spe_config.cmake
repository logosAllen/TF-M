#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(${TFM_TOP_SOURCE_DIR}/config/module_set_common_config.cmake)

# The Configuration sequence is captured in the documentation, in
# docs/getting_started/tfm_build_instructions.rst under Cmake Configuration. If
# the sequence is updated here the docs must also be updated.

include(${TFM_TOP_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/preload.cmake)

tfm_module_set_common_config("SPE")

# Load MCUboot specific default.cmake
if (BL2)
    if (TFM_CODE_SHARING)
        # When TFM_CORE_SHARING = ON, TF-M SPE builds with BL2 together. TF-M
        # SPE build directly fetch generated files from shared binary directory.
        set(BL2_INSTALL_PATH   ${CMAKE_BINARY_DIR}/bl2    CACHE PATH    "BL2 generated file path for TF-M SPE build")
    else()
        # Clear the default BL2 instal path to make sure it is passed in
        set(BL2_INSTALL_PATH   ""                         CACHE PATH    "BL2 install file path for TF-M SPE build")
    endif()
endif()

# Include coprocessor configs
include(${TFM_TOP_SOURCE_DIR}/config/cp_config_default.cmake)

# Load PSA config, setting options not already set
if (TEST_PSA_API)
    include(${TFM_TOP_SOURCE_DIR}/config/tests/config_test_psa_api.cmake)
endif()

# Load defaults, setting options not already set
include(${TFM_TOP_SOURCE_DIR}/config/config_default.cmake)

# Load TF-M regression test suites setting
if (TFM_NS_REG_TEST OR TFM_S_REG_TEST)
    include(${TFM_TEST_PATH}/config/set_config.cmake)
endif()

# Set secure log configs
# It also depends on regression test config
include(${CMAKE_SOURCE_DIR}/config/tfm_secure_log.cmake)

# Control platform build
set(SPE_BUILD ON)
