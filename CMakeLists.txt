#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
# Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon company)
# or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

# CMake 3.21 and above requests projects to specify cpu/arch compile and link flags explicitly in
# Armclang. Link: https://cmake.org/cmake/help/latest/policy/CMP0123.html
# It is aligned with current Armclang toolchain implementation.
# Explictly set this policy to NEW behavior to eliminate long warnings. It shall be set in root
# CMakeLists.txt otherwise project() will throw out the warnings.
if(POLICY CMP0123)
    cmake_policy(SET CMP0123 NEW)
endif()

project("Trusted Firmware-M" NONE)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(utils)
include(remote_library)

############################### Top-level config ###############################

# Root source directory points to the current root directory, for various build
# components to locate dependencies under the root directory.
set(TFM_ROOT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
# Root binary directory to hold build outputs
set(TFM_ROOT_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})

# Build configs passed to external project
set(TFM_BUILD_CONFIGS "")
# Include top-level configurations
include(${CMAKE_CURRENT_SOURCE_DIR}/config/set_top_level_config.cmake)

########################### Top-level build process ############################

include(ExternalProject)
# Make installing silent in the top-level build as those installs are implemented for backward
# compatibility.
set(CMAKE_INSTALL_MESSAGE NEVER)

############################### Bootloader build ######################################

if(BL2 AND BUILD_BOOTLOADER_INDEPENDENT)
    set(BL2_INSTALL_PATH "${TFM_ROOT_BINARY_DIR}/bootloader/install")
    list(APPEND TFM_BUILD_CONFIGS "-DBL2_INSTALL_PATH:PATH=${BL2_INSTALL_PATH}")

    ExternalProject_Add(BL2
        DOWNLOAD_COMMAND ""
        SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/bl2
        BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/bootloader
        INSTALL_DIR      ${BL2_INSTALL_PATH}
        CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${BL2_INSTALL_PATH};
        CMAKE_CACHE_DEFAULT_ARGS ${TFM_BUILD_CONFIGS}
    )

    # Keep backward compatiable to previous build directory
    install(DIRECTORY ${BL2_INSTALL_PATH}/ DESTINATION ${CMAKE_BINARY_DIR}/install)
    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bootloader/bin/ DESTINATION ${CMAKE_BINARY_DIR}/bin)
endif()

################################### TF-M SPE ###################################

list(APPEND SPE_CONFIG_LIST ${TFM_BUILD_CONFIGS})

ExternalProject_Add(TF-M-SPE
    DOWNLOAD_COMMAND ""
    SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/secure_fw
    BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/tfm
    INSTALL_DIR      ${TFM_INSTALL_PATH}
    CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${TFM_INSTALL_PATH}
    CMAKE_CACHE_DEFAULT_ARGS ${SPE_CONFIG_LIST}
)

if (BL2 AND BUILD_BOOTLOADER_INDEPENDENT)
    add_dependencies(TF-M-SPE BL2)
endif()

# Keep backward compatiable to previous build directory
install(DIRECTORY ${TFM_INSTALL_PATH}/ DESTINATION ${CMAKE_BINARY_DIR}/install)
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/tfm/bin DESTINATION ${CMAKE_BINARY_DIR})
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/tfm/generated DESTINATION ${CMAKE_BINARY_DIR})

list(APPEND TFM_BUILD_CONFIGS "-DTFM_INSTALL_PATH:PATH=${TFM_INSTALL_PATH}")

########################## NS example and NS tests #############################

if(NS)
    if(NS_EVALUATION_APP_PATH)
        set(TFM_NS_SOURCE_DIR ${NS_EVALUATION_APP_PATH})
        set(TFM_NS_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/evaluation-app)
        set(TFM_NS_INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/evaluation-app/install)
    else()
        set(TFM_NS_SOURCE_DIR ${TFM_TEST_REPO_PATH}/app)
        set(TFM_NS_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR}/ns)
        set(TFM_NS_INSTALL_DIR ${CMAKE_CURRENT_BINARY_DIR}/ns/install)
    endif()

    list(APPEND NSPE_CONFIG_LIST ${TFM_BUILD_CONFIGS})

    ExternalProject_Add(TF-M-NSPE
        DOWNLOAD_COMMAND ""
        INSTALL_COMMAND  ""
        SOURCE_DIR       ${TFM_NS_SOURCE_DIR}
        BINARY_DIR       ${TFM_NS_BINARY_DIR}
        INSTALL_DIR      ${TFM_NS_INSTALL_DIR}
        CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${TFM_NS_INSTALL_DIR}
        CMAKE_CACHE_DEFAULT_ARGS ${NSPE_CONFIG_LIST}
    )

    add_dependencies(TF-M-NSPE TF-M-SPE)

    # Keep backward compatiable to previous build directory
    install(DIRECTORY ${TFM_NS_BINARY_DIR}/bin DESTINATION ${CMAKE_BINARY_DIR})
endif()
