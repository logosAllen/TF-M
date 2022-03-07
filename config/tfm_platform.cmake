#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(TARGET_PATH "${CMAKE_SOURCE_DIR}/platform/ext/target")

if (IS_ABSOLUTE "${TFM_PLATFORM}")
    file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH ${TARGET_PATH} ${TFM_PLATFORM})
    set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an absolute path." FORCE)
endif()

if (NOT IS_DIRECTORY "${TARGET_PATH}/${TFM_PLATFORM}")
    file(GLOB_RECURSE SUB_DIR LIST_DIRECTORIES true ${TARGET_PATH})
    find_file(PLATFORM_PATH "${TFM_PLATFORM}/preload.cmake" ${SUB_DIR})

    if (PLATFORM_PATH)
        file(RELATIVE_PATH _TMP_PATH  ${TARGET_PATH} ${PLATFORM_PATH})
        string(REPLACE "/preload.cmake" "" TFM_PLATFORM_RELATIVE_PATH ${_TMP_PATH})
        set(TFM_PLATFORM ${TFM_PLATFORM_RELATIVE_PATH} CACHE STRING "Platform to build TF-M for. Must be either a relative path from [TF-M]/platform/ext/target, or an absolute path." FORCE)
    else()
        message(FATAL_ERROR "Platform ${TFM_PLATFORM} is not founded in TF-M")
    endif()
endif()

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS "${TARGET_PATH}/${TFM_PLATFORM}/preload.cmake")
    Message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
else()
    include(platform/ext/target/${TFM_PLATFORM}/preload.cmake)
endif()
