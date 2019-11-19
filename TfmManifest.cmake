#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (NOT DEFINED TFM_ROOT_DIR)
    message(FATAL_ERROR "Incomplete build configuration: TFM_ROOT_DIR is not defined")
endif()

if (NOT DEFINED BUILD_ROOT_DIR)
    # The top level directory where the whole project is built
    message(FATAL_ERROR "Incomplete build configuration: BUILD_ROOT_DIR is not defined")
endif()

if (DEFINED TFM_MANIFEST AND DEFINED TFM_MANIFEST_APPEND)
    message(FATAL_ERROR "TFM_MANIFEST and TFM_MANIFEST_APPEND cannot be defined at the same time!")
endif()

if (DEFINED TFM_GEN_LIST AND DEFINED TFM_GEN_LIST_APPEND)
    message(FATAL_ERROR "TFM_GEN_LIST and TFM_GEN_LIST_APPEND cannot be defined at the same time!")
endif()

#Find Python3.x interpreter
find_package(PythonInterp 3)
if (NOT PYTHONINTERP_FOUND)
    message(FATAL_ERROR "Failed to find Python3.x interpreter. Pyhton3 must be installed and available on the PATH.")
endif()

# Get inputs from cmake command line
# Root of generated files by tools/tfm_parse_manifest_list.py
if (DEFINED TFM_GEN_DIR)
    # Get absolute path
    get_filename_component(TFM_GEN_DIR ${TFM_GEN_DIR} ABSOLUTE BASE_DIR ${BUILD_ROOT_DIR})
else()
    set(TFM_GEN_DIR ${TFM_ROOT_DIR}/tools/tfm_gen)
endif()

# TF-M manifest
if (DEFINED TFM_MANIFEST)
    # Get absolute path
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST} ABSOLUTE BASE_DIR ${BUILD_ROOT_DIR})
    set(TFM_MANIFEST_APPEND "")
elseif (DEFINED TFM_MANIFEST_APPEND)
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST_APPEND} ABSOLUTE BASE_DIR ${BUILD_ROOT_DIR})
    set(TFM_MANIFEST_APPEND "append")
else()
    set(TFM_MANIFEST ${TFM_ROOT_DIR}/tools/tfm_manifest_list.yaml)
endif()

# TF-M generate file list
if (DEFINED TFM_GEN_LIST)
    # Get absolute path
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST} ABSOLUTE BASE_DIR ${BUILD_ROOT_DIR})
    set(TFM_GEN_LIST_APPEND "")
elseif (DEFINED TFM_GEN_LIST_APPEND)
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST_APPEND} ABSOLUTE BASE_DIR ${BUILD_ROOT_DIR})
    set(TFM_GEN_LIST_APPEND "append")
else()
    set(TFM_GEN_LIST ${TFM_ROOT_DIR}/tools/tfm_generated_file_list.yaml)
endif()

set(GEN_FILE_CMD ${PYTHON_EXECUTABLE} tools/tfm_parse_manifest_list.py -o ${TFM_GEN_DIR}
                 -m ${TFM_MANIFEST} ${TFM_MANIFEST_APPEND} -f ${TFM_GEN_LIST} ${TFM_GEN_LIST_APPEND}
                 WORKING_DIRECTORY ${TFM_ROOT_DIR})

macro(tfm_generate_files)
    # Run the tfm_parse_manifest_list.py to generate necessary files
    if (CONFIG_TFM_GENFILES)
        execute_process(COMMAND ${GEN_FILE_CMD} RESULT_VARIABLE ret)
        if (ret)
            message(FATAL_ERROR "Parse manifest list failed!")
        endif()
    endif()
endmacro()
