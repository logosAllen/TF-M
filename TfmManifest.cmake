#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (DEFINED TFM_MANIFEST AND DEFINED TFM_MANIFEST_APPEND)
    message(FATAL_ERROR "TFM_MANIFEST and TFM_MANIFEST_APPEND cannot be defined at the same time!")
endif()

if (DEFINED TFM_GEN_LIST AND DEFINED TFM_GEN_LIST_APPEND)
    message(FATAL_ERROR "TFM_GEN_LIST and TFM_GEN_LIST_APPEND cannot be defined at the same time!")
endif()

set(TFM_ROOT ${CMAKE_CURRENT_LIST_DIR})

#Find Python3.x interpreter
find_package(PythonInterp 3)
if (NOT PYTHONINTERP_FOUND)
    message(FATAL_ERROR "Failed to find Python3.x interpreter. Pyhton3 must be installed and available on the PATH.")
endif()

# Get inputs from cmake command line
# Root of generated files by tools/tfm_parse_manifest_list.py
if (DEFINED TFM_GEN_DIR)
    # Get absolute path
    get_filename_component(TFM_GEN_DIR ${TFM_GEN_DIR} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
endif()

# TF-M manifest
if (DEFINED TFM_MANIFEST)
    # Get absolute path
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_MANIFEST_APPEND "")
elseif (DEFINED TFM_MANIFEST_APPEND)
    get_filename_component(TFM_MANIFEST ${TFM_MANIFEST_APPEND} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_MANIFEST_APPEND "append")
endif()

# TF-M generate file list
if (DEFINED TFM_GEN_LIST)
    # Get absolute path
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_GEN_LIST "")
elseif (DEFINED TFM_GEN_LIST_APPEND)
    get_filename_component(TFM_GEN_LIST ${TFM_GEN_LIST_APPEND} ABSOLUTE BASE_DIR ${CMAKE_CURRENT_BINARY_DIR})
    set(TFM_GEN_LIST_APPEND "append")
endif()

macro(generate_files)
    # Run the tfm_parse_manifest_list.py to generate necessary files
    # Input: the target that needs generated files in run time.
    #        Or none so that files will be generated immediately.
    if (${ARGC} GREATER 1)
        message(FATAL_ERROR "Bad parameter. generate_files only takes 1 parameter at maximun")
    endif()

    # Run script tool to generate files (manifests and linker settings) from the template.
    if (CONFIG_TFM_GENFILES)
        if (${ARGC} EQUAL 0)
            execute_process(COMMAND ${GEN_FILE_CMD} RESULT_VARIABLE ret)
            if (ret)
                message(FATAL_ERROR "Parse manifest list failed!")
            endif()
        else()
            if (NOT TARGET tfm_gen_files)
                add_custom_target(tfm_gen_files ${GEN_FILE_CMD} VERBATIM)
            endif()
            add_dependencies(${ARGV0} tfm_gen_files)
        endif()
    endif()
endmacro()
