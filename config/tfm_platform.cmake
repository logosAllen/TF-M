#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(TARGET_PATH "${CMAKE_SOURCE_DIR}/platform/ext/target")

if (NOT IS_DIRECTORY "${TARGET_PATH}/${TFM_PLATFORM}")
    file(GLOB_RECURSE PLATFORMS ${TARGET_PATH} "preload.cmake")
    list(FILTER PLATFORMS INCLUDE REGEX "${TFM_PLATFORM}")

    if (PLATFORMS)
        get_filename_component(ABOSLUTE_PATH ${PLATFORMS} DIRECTORY)
        set(TFM_PLATFORM ${ABOSLUTE_PATH} CACHE STRING "Target platform set as an absolute path." FORCE)
    endif()
endif()

if (IS_ABSOLUTE "${TFM_PLATFORM}")
    file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH ${TARGET_PATH} ${TFM_PLATFORM})
    set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an absolute path." FORCE)
endif()

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS "${TARGET_PATH}/${TFM_PLATFORM}/preload.cmake" OR NOT EXISTS "${TARGET_PATH}/${TFM_PLATFORM}/CMakeLists.txt")
    Message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
else()
    include(platform/ext/target/${TFM_PLATFORM}/preload.cmake)
endif()
