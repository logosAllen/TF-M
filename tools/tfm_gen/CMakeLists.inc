#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# /*********** WARNING: This is an auto-generated file. Do not edit! ***********/

# This CMake file adds all necessary paths to header file search list for
# generated files

if(NOT DEFINED TFM_ROOT_DIR)
    message(FATAL_ERROR "Please set TFM_ROOT_DIR before including this file.")
endif()

embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/secure_fw/spm ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/secure_fw/services ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/interface/include ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/secure_fw/core ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/secure_fw/core/ipc ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/tools/tfm_gen/interface/include/psa_manifest ABSOLUTE)
