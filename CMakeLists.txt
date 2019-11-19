#-------------------------------------------------------------------------------
# Copyright (c) 2017-2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.7)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include("Common/BuildSys")

if (DEFINED TFM_MANIFEST AND DEFINED TFM_MANIFEST_APPEND)
    message(FATAL_ERROR "TFM_MANIFEST and TFM_MANIFEST_APPEND cannot be defined at the same time!")
endif()

if (DEFINED TFM_GEN_LIST AND DEFINED TFM_GEN_LIST_APPEND)
    message(FATAL_ERROR "TFM_GEN_LIST and TFM_GEN_LIST_APPEND cannot be defined at the same time!")
endif()

set(TFM_ROOT ${CMAKE_CURRENT_LIST_DIR})

# Root of generated files by tools/tfm_parse_manifest_list.py
if (DEFINED TFM_GEN_DIR)
    # Get absolute path
    get_filename_component(TFM_GEN_DIR ${TFM_GEN_DIR} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
else()
    # The default is TF-M root
    set(TFM_GEN_DIR ${TFM_ROOT}/tools/tfm_gen)
endif()

# TF-M manifest
if (DEFINED TFM_MANIFEST)
    # Get absolute path
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_MANIFEST_APPEND "")
elseif (DEFINED TFM_MANIFEST_APPEND)
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST_APPEND} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_MANIFEST_APPEND "append")
else()
    set(TFM_MANIFEST ${TFM_ROOT}/tools/tfm_manifest_list.yaml)
endif()

# TF-M generate file list
if (DEFINED TFM_GEN_LIST)
    # Get absolute path
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_GEN_LIST "")
elseif (DEFINED TFM_GEN_LIST_APPEND)
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST_APPEND} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_GEN_LIST_APPEND "append")
else()
    set(TFM_GEN_LIST ${TFM_ROOT}/tools/tfm_generated_file_list.yaml)
endif()

add_subdirectory(secure_fw)
add_subdirectory(app)
add_subdirectory(bl2/ext/mcuboot)

#Define a top-level generic tfm project
project(tfm LANGUAGES)
