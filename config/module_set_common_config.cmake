#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(TFM_SYSTEM_DSP)
    message(FATAL_ERROR "Hardware DSP is currently not supported in TF-M")
endif()

if(NOT ${CMAKE_GENERATOR} STREQUAL "Unix Makefiles" AND
   NOT ${CMAKE_GENERATOR} STREQUAL "Ninja")
    Message(FATAL_ERROR "Unsupported generator ${CMAKE_GENERATOR}. Hint: Try -G\"Unix Makefiles\"")
endif()

list(APPEND CMAKE_MODULE_PATH ${TFM_ROOT_SOURCE_DIR}/cmake)

############################### Compiler configuration #########################

#Legacy compat option - load CMAKE_TOOLCHAIN_FILE as a TFM_TOOLCHAIN_FILE
if (CMAKE_TOOLCHAIN_FILE)
    message(DEPRECATION "SETTING CMAKE_TOOLCHAIN_FILE is deprecated. It has been replaced with TFM_TOOLCHAIN_FILE.")
    message(DEPRECATION "INTERPRETING -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE} as -DTFM_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE}")
    set(TFM_TOOLCHAIN_FILE ${CMAKE_TOOLCHAIN_FILE})
    unset(CMAKE_TOOLCHAIN_FILE)
endif()

if (NOT IS_ABSOLUTE ${TFM_TOOLCHAIN_FILE})
    message(FATAL_ERROR "SETTING CMAKE_TOOLCHAIN_FILE no longer accepts relative paths. Please supply an absolute path or instead use TFM_TOOLCHAIN_FILE (which does accept relative paths)")
endif()

# Common configurations shared by modules.
macro(tfm_module_set_common_config)

# The Configuration sequence is captured in the documentation, in
# docs/getting_started/tfm_build_instructions.rst under Cmake Configuration. If
# the sequence is updated here the docs must also be updated.

    set(CONFIG_PATH ${TFM_ROOT_SOURCE_DIR}/config)
    set(PLATFORM_DIR ${TFM_ROOT_SOURCE_DIR}/platform)

    # Load extra config
    if (TFM_EXTRA_CONFIG_PATH)
        include(${TFM_EXTRA_CONFIG_PATH})
    endif()

    # Load build type config, setting options not already set
    string(TOLOWER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_LOWERCASE)
    if (EXISTS ${TFM_ROOT_SOURCE_DIR}/config/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
        include(${TFM_ROOT_SOURCE_DIR}/config/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
    endif()

    # Parse tf-m-tests config prior to platform specific config.cmake
    # Some platforms select different configuration according when regression tests
    # are enabled.
    include(${TFM_ROOT_SOURCE_DIR}/lib/ext/tf-m-tests/pre_parse.cmake)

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
        include(${TFM_ROOT_SOURCE_DIR}/config/profile/${TFM_PROFILE}.cmake)
    endif()

    include(${TFM_ROOT_SOURCE_DIR}/config/tfm_build_log_config.cmake)

    # Load TF-M model specific default config
    if (TFM_LIB_MODEL)
        include(${TFM_ROOT_SOURCE_DIR}/config/tfm_library_config_default.cmake)
    elseif (CONFIG_TFM_SPM_BACKEND STREQUAL "SFN")
        include(${TFM_ROOT_SOURCE_DIR}/config/tfm_sfn_config_default.cmake)
    else() #The default backend is IPC
        include(${TFM_ROOT_SOURCE_DIR}/config/tfm_ipc_config_default.cmake)
    endif()

    # Include coprocessor configs
    include(${TFM_ROOT_SOURCE_DIR}/config/cp_config_default.cmake)
endmacro()
