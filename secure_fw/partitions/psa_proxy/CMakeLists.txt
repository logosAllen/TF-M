#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.7)

# Tell cmake where our modules can be found
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_LIST_DIR}/../../../cmake)

###Some project global settings
set (TFM_PSA_PROXY_DIR "${CMAKE_CURRENT_LIST_DIR}")
get_filename_component(TFM_ROOT_DIR "${TFM_PSA_PROXY_DIR}/../../.." ABSOLUTE)

#Include common stuff to control cmake.
include("Common/BuildSys")

#Start an embedded project.
embedded_project_start(CONFIG "${TFM_ROOT_DIR}/configs/ConfigDefault.cmake")
project(tfm_psa_proxy LANGUAGES ASM C)
embedded_project_fixup()

###Get the definition of what files we need to build
include(CMakeLists.inc)

if (NOT DEFINED TFM_LVL)
	message(FATAL_ERROR "Incomplete build configuration: TFM_LVL is undefined. ")
endif()

add_library(tfm_psa_proxy STATIC ${ALL_SRC_ASM} ${ALL_SRC_C})
embedded_set_target_compile_defines(TARGET tfm_psa_proxy LANGUAGE C DEFINES __thumb2__ TFM_LVL=${TFM_LVL})
if (DEFINED CMSE_FLAGS)
	embedded_set_target_compile_flags(TARGET tfm_psa_proxy LANGUAGE C APPEND FLAGS ${CMSE_FLAGS})
endif()

#Set common compiler and linker flags
config_setting_shared_compiler_flags(tfm_psa_proxy)
config_setting_shared_linker_flags(tfm_psa_proxy)

embedded_project_end(tfm_psa_proxy)
