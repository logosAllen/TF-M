#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

project("Trusted Firmware M" NONE)

######################### Top-level configuration ##############################

if (IS_ABSOLUTE "${TFM_PLATFORM}")
    file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target"
        ${TFM_PLATFORM})
    set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an absolute path." FORCE)
endif()

# top-level source directory points to the current root directory, for various
# build module to locate other modules under the root directory.
set(TFM_TOP_SOURCE_DIR    ${CMAKE_CURRENT_SOURCE_DIR} CACHE PATH "Path to the root directory of trusted-firmware-m source")
# Some platforms install files into root binary directory.
# Keep them in the root for backward compatibility.
set(TFM_TOP_BINARY_DIR    ${CMAKE_CURRENT_BINARY_DIR} CACHE PATH "Path of the root binary directory for backward compatiblity")

# Load platform configs, especially whether NS is selected
if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
    include(${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/config.cmake)
endif()

# Include top-level configurations
include(${CMAKE_CURRENT_SOURCE_DIR}/config/top_level_config_default.cmake)

########################### External dependencies ##############################

# Fetch external project as request
set(FETCHCONTENT_BASE_DIR ${CMAKE_BINARY_DIR}/lib/ext CACHE STRING "" FORCE)

# Fetch tf-m-tests repo during config, if NS or regression test is required.
# Therefore tf-m-tests configs can be set with TF-M configs since their configs
# are coupled.
include(${CMAKE_CURRENT_SOURCE_DIR}/lib/ext/tf-m-tests/tf-m-tests.cmake)
if (TEST_PSA_API)
    # Pass PSA Arch test path to TF-M-NSPE
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/lib/ext/psa_arch_tests)
endif()

# Specify Mbed TLS path and therefore TF-M and BL2 can both be aware of it.
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/lib/ext/mbedcrypto)

########################### Collect args #######################################

# Collect arguments via command line. Those arguments will be passed to TF-M-SPE
# and TF-M-NPSE build
# Those arguments shall not be populated by the settings parsed below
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

    # Unnecessary to pass NS argument to TF-M-SPE or TF-M-NSPE build
    # During TF-M-SPE build, NS = OFF tells platforms to build secure libraries.
    # During TF-M-NSPE build, NS = ON always. NS = ON tells platforms to build
    # non-secure libraries.
    if ("${CACHE_ARG}" STREQUAL "NS")
        continue()
    endif()

    get_property(CACHE_ARG_TYPE CACHE ${CACHE_ARG} PROPERTY TYPE)
    list(APPEND COMMAND_LINE_CONFIGS "-D${CACHE_ARG}:${CACHE_ARG_TYPE}=${${CACHE_ARG}}")
endforeach()

########################### Top-level build process ############################

include(ExternalProject)

############################### BL2 build ######################################

if(BL2)
    set(BL2_INSTALL_PATH ${CMAKE_CURRENT_BINARY_DIR}/bl2/install)

    if(NOT TFM_CODE_SHARING)
        ExternalProject_Add(BL2
            DOWNLOAD_COMMAND ""
            SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/bl2
            BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/bl2
            INSTALL_DIR      ${BL2_INSTALL_PATH}
            CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${BL2_INSTALL_PATH};
            CMAKE_CACHE_DEFAULT_ARGS ${COMMAND_LINE_CONFIGS}
        )

        ExternalProject_Get_Property(BL2 BINARY_DIR)
        set(BL2_BINARY_DIR ${BINARY_DIR})
        install(DIRECTORY ${BL2_BINARY_DIR}/bin/ DESTINATION ${CMAKE_BINARY_DIR}/bin)
    endif()

    list(APPEND COMMAND_LINE_CONFIGS "-DBL2_INSTALL_PATH:PATH=${BL2_INSTALL_PATH}")
endif()

################################### TF-M SPE ###################################

list(APPEND COMMAND_LINE_CONFIGS "-DTFM_INSTALL_PATH:PATH=${TFM_INSTALL_PATH}")
list(APPEND SPE_CONFIG_LIST ${COMMAND_LINE_CONFIGS})

ExternalProject_Add(TF-M-SPE
    DOWNLOAD_COMMAND ""
    SOURCE_DIR       ${CMAKE_CURRENT_SOURCE_DIR}/secure_fw
    BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/tf-m
    INSTALL_DIR      ${TFM_INSTALL_PATH}
    CMAKE_ARGS       -DCMAKE_INSTALL_PREFIX:PATH=${TFM_INSTALL_PATH};
                     -DNS:BOOL=OFF
    CMAKE_CACHE_DEFAULT_ARGS ${SPE_CONFIG_LIST}
)

if (BL2 AND NOT TFM_CODE_SHARING)
    add_dependencies(TF-M-SPE BL2)
endif()

ExternalProject_Get_Property(TF-M-SPE BINARY_DIR)
SET(TFM_BINARY_DIR ${BINARY_DIR})
install(DIRECTORY ${TFM_BINARY_DIR}/bin/ DESTINATION ${CMAKE_BINARY_DIR}/bin)
# Keep backward compatiable to previous build directory
install(DIRECTORY ${TFM_INSTALL_PATH}/ DESTINATION ${CMAKE_BINARY_DIR}/install)
install(DIRECTORY ${TFM_BINARY_DIR}/generated/ DESTINATION ${CMAKE_BINARY_DIR}/generated)

########################## NS example and NS tests #############################

if (NS)
    list(APPEND NSPE_CONFIG_LIST ${COMMAND_LINE_CONFIGS})

    ExternalProject_Add(TF-M-NSPE
        DOWNLOAD_COMMAND ""
        INSTALL_COMMAND  ""
        SOURCE_DIR       ${TFM_APP_PATH}
        BINARY_DIR       ${CMAKE_CURRENT_BINARY_DIR}/tf-m-tests
        CMAKE_ARGS       -DNS:BOOL=ON;
                         -DCMAKE_INSTALL_PREFIX:PATH=${CMAKE_CURRENT_BINARY_DIR}/tf-m-tests/install;
        CMAKE_CACHE_DEFAULT_ARGS ${NSPE_CONFIG_LIST}
    )

    add_dependencies(TF-M-NSPE TF-M-SPE)

    ExternalProject_Get_Property(TF-M-NSPE BINARY_DIR)
    SET(TFM_NSPE_BINARY_DIR ${BINARY_DIR})
    install(DIRECTORY ${TFM_NSPE_BINARY_DIR}/bin/ DESTINATION ${CMAKE_BINARY_DIR}/bin)
endif()
