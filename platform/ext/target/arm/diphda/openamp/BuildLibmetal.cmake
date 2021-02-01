#-------------------------------------------------------------------------------
# Copyright (c) 2020 Linaro Limited
#
# SPDX-License-Identifier: BSD-3-Clause
#
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#-------------------------------------------------------------------------------

#When included, this file will add a target to build the libmetal library with
#the same compilation setting as used by the file including this one.
cmake_minimum_required(VERSION 3.7)

if(NOT DEFINED LIBMETAL_TARGET_NAME)
        message(FATAL_ERROR "Please set LIBMETAL_TARGET_NAME before including this file.")
endif()

set (LIBMETAL_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/libmetal")
set (LIBMETAL_INSTALL_DIR "${LIBMETAL_BINARY_DIR}/libmetal_install")

if(NOT LIBMETAL_DEBUG)
	set(LIBMETAL_BUILD_TYPE "Release")
else()
        set(LIBMETAL_BUILD_TYPE "Debug")
endif()

set (TFM_C_FLAGS "-mcpu=cortex-m0plus  -fshort-enums -fshort-wchar -funsigned-char -msoft-float -ffunction-sections -fdata-sections --specs=nano.specs -fno-builtin -Wall -Wextra")

#Build libmetal as external project.
include(ExternalProject)

externalproject_add(${LIBMETAL_TARGET_NAME}
        SOURCE_DIR ${LIBMETAL_SOURCE_DIR}
        GIT_REPOSITORY https://github.com/OpenAMP/libmetal.git
        GIT_TAG ${LIBMETAL_VERSION}

        #Inherit the build setting of this project
        CMAKE_ARGS -DCMAKE_BUILD_TYPE=${LIBMETAL_BUILD_TYPE}

        #C compiler settings
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER:string=${CMAKE_C_COMPILER}
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER_ID:string=${CMAKE_C_COMPILER_ID}
        CMAKE_CACHE_ARGS -DCMAKE_TOOLCHAIN_FILE:string=${LIBMETAL_SOURCE_DIR}/cmake/platforms/cross-generic-gcc.cmake
        CMAKE_CACHE_ARGS -DCMAKE_C_FLAGS_DEBUG:string=${CMAKE_C_FLAGS_DEBUG}
        CMAKE_CACHE_ARGS -DCMAKE_C_OUTPUT_EXTENSION:string=.o
        CMAKE_CACHE_ARGS -DCMAKE_C_COMPILER_WORKS:bool=true

        CMAKE_CACHE_ARGS -DCMAKE_SYSTEM_PROCESSOR:string=arm
        CMAKE_CACHE_ARGS -DMACHINE:string=template
        CMAKE_CACHE_ARGS -DCROSS_PREFIX:string=arm-none-eabi-
        CMAKE_CACHE_ARGS -DCMAKE_C_FLAGS:string=${TFM_C_FLAGS}

        #Install location
        CMAKE_CACHE_ARGS -DCMAKE_INSTALL_PREFIX:string=${LIBMETAL_INSTALL_DIR}

        BINARY_DIR ${LIBMETAL_BINARY_DIR})
