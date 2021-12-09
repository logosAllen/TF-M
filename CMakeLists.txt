#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
# Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon company)
# or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

project("Trusted Firmware M" NONE)

############################## Collect args ####################################

# The default build type is MinSizeRel. If debug symbols are needed then
# -DCMAKE_BUILD_TYPE=debug should be used (likewise with other build types)
if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "MinSizeRel" CACHE STRING "Build type: [Debug, Release, RelWithDebInfo, MinSizeRel]" FORCE)
endif()

# Collect arguments via command line. Those arguments will be passed to TF-M-SPE
# and TF-M-NPSE build
# Those arguments shall not be populated by the settings parsed inside each ExternalProject_Add()
get_cmake_property(CACHE_ARGS CACHE_VARIABLES)
foreach(CACHE_ARG ${CACHE_ARGS})
    string(REGEX MATCH "^CMAKE_.*" _ARG_FOUND "${CACHE_ARG}")
    if (_ARG_FOUND)
        if ("${CACHE_ARG}" STREQUAL "CMAKE_BUILD_TYPE" OR
            "${CACHE_ARG}" STREQUAL "CMAKE_GENERATOR")
            get_property(CACHE_ARG_TYPE CACHE ${CACHE_ARG} PROPERTY TYPE)
            list(APPEND COMMAND_LINE_CONFIGS "-D${CACHE_ARG}:${CACHE_ARG_TYPE}=${${CACHE_ARG}}")
        else()
            continue()
        endif()
    endif()

    get_property(CACHE_ARG_TYPE CACHE ${CACHE_ARG} PROPERTY TYPE)
    list(APPEND COMMAND_LINE_CONFIGS "-D${CACHE_ARG}:${CACHE_ARG_TYPE}=${${CACHE_ARG}}")
endforeach()

######################### Top-level configuration ##############################

# Root source directory points to the current root directory, for various build
# components to locate dependencies under the root directory.
set(TFM_ROOT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
list(APPEND COMMAND_LINE_CONFIGS "-DTFM_ROOT_SOURCE_DIR:PATH=${TFM_ROOT_SOURCE_DIR}")
# Root binary directory to hold build outputs
set(TFM_ROOT_BINARY_DIR ${CMAKE_CURRENT_BINARY_DIR})
list(APPEND COMMAND_LINE_CONFIGS "-DTFM_ROOT_BINARY_DIR:PATH=${TFM_ROOT_BINARY_DIR}")

# Include top-level configurations
include(${CMAKE_SOURCE_DIR}/config/set_top_level_config.cmake)

############################### Compiler configuration #########################

if(NOT ${CMAKE_GENERATOR} STREQUAL "Unix Makefiles" AND
   NOT ${CMAKE_GENERATOR} STREQUAL "Ninja")
    Message(FATAL_ERROR "Unsupported generator ${CMAKE_GENERATOR}. Hint: Try -G\"Unix Makefiles\"")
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

############################# External dependencies ############################

# Fetch tf-m-tests repo in advanced if it is required to be downloaded.
# Otherwise it is difficult for top-level project to be aware of the tf-m-tests source directory.
include(${CMAKE_CURRENT_SOURCE_DIR}/lib/ext/tf-m-tests/fetch_repo.cmake)
list(APPEND COMMAND_LINE_CONFIGS "-DTFM_TEST_REPO_PATH:PATH=${TFM_TEST_REPO_PATH}")
list(APPEND COMMAND_LINE_CONFIGS "-DTFM_TEST_PATH:PATH=${TFM_TEST_PATH}")

# If SHARED_REPO_PATH_FILE already exists, keep it as an old version.
if(EXISTS ${SHARED_REPO_PATH_FILE})
    file(RENAME ${SHARED_REPO_PATH_FILE} "${SHARED_REPO_PATH_FILE}.old")
endif()
file(TOUCH ${SHARED_REPO_PATH_FILE})
list(APPEND COMMAND_LINE_CONFIGS "-DSHARED_REPO_PATH_FILE:PATH=${SHARED_REPO_PATH_FILE}")

########################### Top-level build process ############################

include(ExternalProject)

############################### Bootloader build ######################################

if(BL2 OR BL1)
    set(BL2_INSTALL_PATH ${CMAKE_CURRENT_BINARY_DIR}/bootloader/install)
    list(APPEND COMMAND_LINE_CONFIGS "-DBL2_INSTALL_PATH:PATH=${BL2_INSTALL_PATH}")

    if(BL2 AND NOT TFM_CODE_SHARING)
        ExternalProject_Add(BL2
            DOWNLOAD_COMMAND ""
            SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/bl2
            BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/bootloader
            INSTALL_DIR      ${BL2_INSTALL_PATH}
            CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${BL2_INSTALL_PATH};
            CMAKE_CACHE_DEFAULT_ARGS ${COMMAND_LINE_CONFIGS}
        )

        # Keep backward compatiable to previous build directory
        install(DIRECTORY ${BL2_INSTALL_PATH}/ DESTINATION ${CMAKE_BINARY_DIR}/install)
        install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/bootloader/bin/ DESTINATION ${CMAKE_BINARY_DIR}/bin)
    endif()
endif()

################################### TF-M SPE ###################################

list(APPEND COMMAND_LINE_CONFIGS "-DTFM_INSTALL_PATH:PATH=${TFM_INSTALL_PATH}")
list(APPEND SPE_CONFIG_LIST ${COMMAND_LINE_CONFIGS})

ExternalProject_Add(TF-M-SPE
    DOWNLOAD_COMMAND ""
    SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/secure_fw
    BINARY_DIR       ${TFM_BINARY_DIR}
    INSTALL_DIR      ${TFM_INSTALL_PATH}
    CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${TFM_INSTALL_PATH}
    CMAKE_CACHE_DEFAULT_ARGS ${SPE_CONFIG_LIST}
)

if (BL2 AND NOT TFM_CODE_SHARING)
    add_dependencies(TF-M-SPE BL2)
endif()

# Keep backward compatiable to previous build directory
install(DIRECTORY ${TFM_INSTALL_PATH}/ DESTINATION ${CMAKE_BINARY_DIR}/install)
install(DIRECTORY ${TFM_BINARY_DIR}/bin DESTINATION ${CMAKE_BINARY_DIR})
install(DIRECTORY ${TFM_BINARY_DIR}/generated DESTINATION ${CMAKE_BINARY_DIR})

list(APPEND COMMAND_LINE_CONFIGS "-DTFM_INSTALL_PATH:PATH=${TFM_INSTALL_PATH}")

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

    list(APPEND NSPE_CONFIG_LIST ${COMMAND_LINE_CONFIGS})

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
