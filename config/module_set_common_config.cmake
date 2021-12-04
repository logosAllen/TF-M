#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

list(APPEND CMAKE_MODULE_PATH ${TFM_ROOT_SOURCE_DIR}/cmake)

# The Configuration sequence is captured in the documentation, in
# docs/getting_started/tfm_build_instructions.rst under Cmake Configuration. If
# the sequence is updated here the docs must also be updated.

# Load extra config
if (TFM_EXTRA_CONFIG_PATH)
    include(${TFM_EXTRA_CONFIG_PATH})
endif()

# Load build type config, setting options not already set
string(TOLOWER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_LOWERCASE)
if (EXISTS ${CMAKE_CURRENT_LIST_DIR}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
    include(${CMAKE_CURRENT_LIST_DIR}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
endif()

# Load platform config, setting options not already set
if (EXISTS ${TFM_ROOT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
    include(${TFM_ROOT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
endif()

# Load accelerator config, setting options not already set
if (CRYPTO_HW_ACCELERATOR)
    if (EXISTS ${TFM_ROOT_SOURCE_DIR}/platform/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
        include(${TFM_ROOT_SOURCE_DIR}/platform/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
    endif()
endif()

# Load profile config, setting options not already set
if (TFM_PROFILE)
    include(${CMAKE_CURRENT_LIST_DIR}/profile/${TFM_PROFILE}.cmake)
endif()

include(${CMAKE_CURRENT_LIST_DIR}/tfm_build_log_config.cmake)

# Load TF-M model specific default config
if (TFM_LIB_MODEL)
    include(${CMAKE_CURRENT_LIST_DIR}/tfm_library_config_default.cmake)
elseif (CONFIG_TFM_SPM_BACKEND STREQUAL "SFN")
    include(${CMAKE_CURRENT_LIST_DIR}/tfm_sfn_config_default.cmake)
else() #The default backend is IPC
    include(${CMAKE_CURRENT_LIST_DIR}/tfm_ipc_config_default.cmake)
endif()

# Include coprocessor configs
include(${CMAKE_CURRENT_LIST_DIR}/cp_config_default.cmake)
