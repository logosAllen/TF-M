#-------------------------------------------------------------------------------
# Copyright (c) 2017, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.7)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include("Common/BuildSys")

if(NOT DEFINED BUILD_SECURE_BIN_ONLY)
	set(BUILD_SECURE_BIN_ONLY "NO")
endif()

if(${BUILD_SECURE_BIN_ONLY} STREQUAL "YES")
	message(STATUS "Building SECURE binary only")
	add_subdirectory(secure_fw)
else()
	message(STATUS "Building both SECURE and NON-SECURE binaries")
	set(BUILD_SECURE_BIN_ONLY "NO")
	add_subdirectory(app)
endif()

add_subdirectory(bl2/ext/mcuboot)

#Define a top-level generic tfm project
project(tfm LANGUAGES)
