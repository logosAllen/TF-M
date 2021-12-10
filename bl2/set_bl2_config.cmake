#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT TFM_CODE_SHARING)
    include(${TFM_TOP_SOURCE_DIR}/config/module_set_common_config.cmake)

    # The Configuration sequence is captured in the documentation, in
    # docs/getting_started/tfm_build_instructions.rst under Cmake Configuration.
    # If the sequence is updated here the docs must also be updated.
    include(${TFM_TOP_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/preload.cmake)

    tfm_module_set_common_config("BL")

    # Load defaults, setting options not already set
    include(${TFM_TOP_SOURCE_DIR}/config/config_default.cmake)

    # When TFM_CORE_SHARING = OFF, BL2 is built as an independent project.
    # TF-M SPE build shall fetche BL2 files installed in the install directory.
    set(BL2_INSTALL_PATH   ${CMAKE_BINARY_DIR}/install    CACHE PATH "Path to which to install BL2 files")

    # BL2 owns its specific root binary directory when TFM_CORE_SHARING = OFF.
    set(BL2_BINARY_DIR     ${CMAKE_BINARY_DIR})
else()
    # When TFM_CODE_SHARING = ON, BL2 is built under TF-M SPE. BL2 root binary
    # directory is under trustedfirmware-m root binary directory.
    set(BL2_BINARY_DIR     ${CMAKE_BINARY_DIR}/bl2)
endif()

# Platform build control
set(BL_BUILD ON)
# Turn of SPE_BUILD in case code sharing is enabled. Therefore BL platform is
# still built with BL_BUILD when BL2 is built as a subdirectory under TF-M SPE
# when code sharing is enabled.
set(SPE_BUILD OFF)
