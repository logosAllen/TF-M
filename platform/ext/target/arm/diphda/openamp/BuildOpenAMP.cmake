#-------------------------------------------------------------------------------
# Copyright (c) 2020 Linaro Limited
#
# SPDX-License-Identifier: BSD-3-Clause
#
# Copyright (c) 2017-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#-------------------------------------------------------------------------------

#When included, this file will add a target to build the openAMP library with
#the same compilation setting as used by the file including this one.
cmake_minimum_required(VERSION 3.7)

if(NOT DEFINED LIBOPENAMP_TARGET_NAME)
        message(FATAL_ERROR "Please set LIBOPENAMP_TARGET_NAME before including this file.")
endif()

set (LIBOPENAMP_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/libopen_amp")
set (LIBOPENAMP_INSTALL_DIR "${LIBOPENAMP_BINARY_DIR}/libopen_amp_install")

if(NOT LIBOPENAMP_DEBUG)
	set(LIBOPENAMP_BUILD_TYPE "Release")
else()
        set(LIBOPENAMP_BUILD_TYPE "Debug")
endif()

set (TFM_C_FLAGS "-mcpu=cortex-m0plus  -fshort-enums -fshort-wchar -funsigned-char -msoft-float -ffunction-sections -fdata-sections --specs=nano.specs -fno-builtin -Wall -Wextra")

#Build libopen_amp as external project.
include(ExternalProject)

externalproject_add(${LIBOPENAMP_TARGET_NAME}
        SOURCE_DIR ${LIBOPENAMP_SOURCE_DIR}
        GIT_REPOSITORY https://github.com/OpenAMP/open-amp.git
        GIT_TAG ${OEPNAMP_VERSION}

        #Inherit the build setting of this project
        CMAKE_ARGS -DCMAKE_BUILD_TYPE=${LIBOPENAMP_BUILD_TYPE}

        #C compiler settings
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER:string=${CMAKE_C_COMPILER}
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER_ID:string=${CMAKE_C_COMPILER_ID}
        CMAKE_CACHE_ARGS -DCMAKE_TOOLCHAIN_FILE:string=${LIBOPENAMP_SOURCE_DIR}/cmake/platforms/cross_generic_gcc.cmake
        CMAKE_CACHE_ARGS -DCMAKE_C_FLAGS_DEBUG:string=${CMAKE_C_FLAGS_DEBUG}
        CMAKE_CACHE_ARGS -DLIBMETAL_INCLUDE_DIR:string=${CMAKE_CURRENT_BINARY_DIR}/libmetal/lib/include
        CMAKE_CACHE_ARGS -DLIBMETAL_LIB:string=${CMAKE_CURRENT_BINARY_DIR}/libmetal/lib

        CMAKE_CACHE_ARGS -DCMAKE_C_OUTPUT_EXTENSION:string=.o
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER_WORKS:bool=true

        CMAKE_CACHE_ARGS -DCMAKE_SYSTEM_PROCESSOR:string=arm
        CMAKE_CACHE_ARGS -DMACHINE:string=template
        CMAKE_CACHE_ARGS -DCROSS_PREFIX:string=arm-none-eabi-
        CMAKE_CACHE_ARGS -DCMAKE_C_FLAGS:string=${TFM_C_FLAGS}
        CMAKE_CACHE_ARGS -DRPMSG_BUFFER_SIZE:string=512

        #Install location
        CMAKE_CACHE_ARGS -DCMAKE_INSTALL_PREFIX:string=${LIBOPENAMP_INSTALL_DIR}

        BINARY_DIR ${LIBOPENAMP_BINARY_DIR})
