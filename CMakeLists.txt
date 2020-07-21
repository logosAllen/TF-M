#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)

project("Trusted Firmware M" VERSION 1.0.1 LANGUAGES C ASM)
set(TFM_VERSION ${PROJECT_VERSION})

# # Some compiler flags depend on the CPU / platform config. This include should
# be run before anything else so the compiler can be configured properly.
include(platform/ext/target/${TFM_PLATFORM}/preload.cmake)

# The default build type is minsizerel. If debug symbols are needed then
# -DCMAKE_BUILD_TYPE=debug should be used (likewise with other build types)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "MinSizeRel" CACHE STRING
        "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]"
        FORCE
    )
endif()

#TODO options
set(BL2 ON CACHE BOOL "Whether to build BL2")
set(NS ON CACHE BOOL "Whether to build NS app")
set(MBEDCRYPTO_VERSION "3.0.1" CACHE STRING "The version of mbed-crypto to use")
set(MBEDCRYPTO_PATH "DOWNLOAD" CACHE PATH "Path to mbed-crypto (or DOWNLOAD to get automatically")
set(CMSIS_5_VERSION "5.5.0" CACHE STRING "The version of CMSIS_5 to use")
set(CMSIS_5_PATH "DOWNLOAD" CACHE PATH "Path to CMSIS_5 (or DOWNLOAD to get automatically")
set(MCUBOOT_IMAGE_NUMBER "2" CACHE STRING "")
set(DAUTH_CHIP_DEFAULT ON CACHE BOOL "")
set(PS_ENCRYPTION ON CACHE BOOL "")
set(DOCS OFF CACHE BOOL "Enable documentation build targets")

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

#TODO options
# include(configs/${PROJ_CONFIG}.cmake)

add_subdirectory(lib/ext)
add_subdirectory(tools)
add_subdirectory(platform)
add_subdirectory(interface)
add_subdirectory(secure_fw)

if (DOCS)
    add_subdirectory(docs)
endif()

if(NS)
    add_subdirectory(app)
endif()

if(BL2)
    add_subdirectory(bl2)
endif()

if(TEST_S OR TEST_NS)
    add_subdirectory(test)
endif()

include(cmake/install.cmake)

if(CRYPTO_HW_ACCELERATOR)
    add_subdirectory(platform/ext/accelerator)
endif()
