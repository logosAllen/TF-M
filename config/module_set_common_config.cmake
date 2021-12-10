#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (IS_ABSOLUTE "${TFM_PLATFORM}")
    file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH
         "${TFM_TOP_SOURCE_DIR}/platform/ext/target"
         ${TFM_PLATFORM})
    set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an absolute path." FORCE)
endif()

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS ${TFM_TOP_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/preload.cmake)
    message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
endif()

# The default build type is release. If debug symbols are needed then
# -DCMAKE_BUILD_TYPE=debug should be used (likewise with other build types)
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]" FORCE)
endif()

if(TFM_SYSTEM_MVE)
    message(FATAL_ERROR "Hardware MVE is currently not supported in TF-M")
endif()
if(TFM_SYSTEM_DSP)
    message(FATAL_ERROR "Hardware DSP is currently not supported in TF-M")
endif()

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

if(NOT ${CMAKE_GENERATOR} STREQUAL "Unix Makefiles" AND
   NOT ${CMAKE_GENERATOR} STREQUAL "Ninja")
    message(FATAL_ERROR "Unsupported generator ${CMAKE_GENERATOR}. Hint: Try -G\"Unix Makefiles\"")
endif()

list(APPEND CMAKE_MODULE_PATH ${TFM_TOP_SOURCE_DIR}/cmake)

# Common configurations shared by modules.
# BUILD_MODULE: specify the current module currently in build
#     - SPE:   TF-M SPE build
#     - NSPE:  Non-secure side build
#     - BL:    Bootloader build
macro(tfm_module_set_common_config BUILD_MODULE)

# The Configuration sequence is captured in the documentation, in
# docs/getting_started/tfm_build_instructions.rst under Cmake Configuration. If
# the sequence is updated here the docs must also be updated.

    set(CONFIG_PATH ${TFM_TOP_SOURCE_DIR}/config)
    set(PLATFORM_DIR ${TFM_TOP_SOURCE_DIR}/platform)

    set(CURRENT_BUILD_MODULE ${BUILD_MODULE})
    if ((NOT CURRENT_BUILD_MODULE STREQUAL "SPE") AND
        (NOT CURRENT_BUILD_MODULE STREQUAL "NSPE") AND
        (NOT CURRENT_BUILD_MODULE STREQUAL "BL"))
        message(FATAL_ERROR "Invalid current module in build.")
    endif()

    # Load extra config
    if (TFM_EXTRA_CONFIG_PATH)
        include(${TFM_EXTRA_CONFIG_PATH})
    endif()

    # Load build type config, setting options not already set
    string(TOLOWER "${CMAKE_BUILD_TYPE}" CMAKE_BUILD_TYPE_LOWERCASE)
    if (EXISTS ${CONFIG_PATH}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
        include(${CONFIG_PATH}/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
    endif()

    # Load platform config, setting options not already set
    if (EXISTS ${PLATFORM_DIR}/ext/target/${TFM_PLATFORM}/config.cmake)
        include(${PLATFORM_DIR}/ext/target/${TFM_PLATFORM}/config.cmake)
    endif()

    # Load accelerator config, setting options not already set
    if (CRYPTO_HW_ACCELERATOR)
        if (EXISTS ${PLATFORM_DIR}/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
            include(${PLATFORM_DIR}/ext/accelerator/${CRYPTO_HW_ACCELERATOR_TYPE}/config.cmake)
        endif()
    endif()

    # Load profile config, setting options not already set
    if (TFM_PROFILE)
        include(${CONFIG_PATH}/profile/${TFM_PROFILE}.cmake)
    endif()

    # Load TF-M model specific default config
    if (TFM_LIB_MODEL)
        include(${CONFIG_PATH}/tfm_library_config_default.cmake)
    else()
        include(${CONFIG_PATH}/tfm_ipc_config_default.cmake)
    endif()

    if (NOT DEFINED BL2 OR BL2)
        # In theory, BL2 specific configs are only required in SPE build. NSPE
        # can fetch some BL2 configuration values from exported config file.
        # However, BL2 speific configs are mixed with other TF-M configs in
        # config checks. Therefore BL2 configs shall be included in the common
        # config routine. It requires to split configs more clearly.
        include(${TFM_TOP_SOURCE_DIR}/bl2/ext/mcuboot/mcuboot_default_config.cmake)
    endif()
endmacro()
