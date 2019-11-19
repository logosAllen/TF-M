#-------------------------------------------------------------------------------
# Copyright (c) 2017-2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.7)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include("Common/BuildSys")

# Generate tf-m dependency list in json format and return
if(DEFINED GEN_DEPS)
    if(DEFINED DEPS_FILE)
        generate_tfm_dependencies_json(${GEN_DEPS} ${DEPS_FILE})
    else()
        unset(GEN_DEPS CACHE)
        message(FATAL_ERROR "DEPS_FILE option cannot be empty")
    endif()
    return()
endif()

add_subdirectory(secure_fw)
add_subdirectory(app)
add_subdirectory(bl2/ext/mcuboot)

#Define a top-level generic tfm project
project(tfm LANGUAGES)
