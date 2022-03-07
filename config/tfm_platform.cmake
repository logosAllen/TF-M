#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# If TFM_PLATFORM has "/", it may be relative or absolute path. Otherwise, it is
# just a platform name. CMAKE will search in platform/ext/target to find its
# platform configuration file.
string(FIND ${TFM_PLATFORM} "/" _IS_NOT_PLATFORM_NAME)

if (_IS_NOT_PLATFORM_NAME)
    set(_LOOP_COUNT 0)
    set(_EXIST_PLATFORM OFF)
    set(_PLATFORM_PATH "${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target/")
    while(_LOOP_COUNT LESS 5)
        # Search subdirectories under target which contain preload.cmake
        string(APPEND _PLATFORM_PATH "*/")
        string(CONCAT _SEARCH_PATH ${_PLATFORM_PATH} "preload.cmake")
        file(GLOB _PLATFORM_FILE_PATHS ${_SEARCH_PATH})

        foreach(PLATFORM_FILE ${_PLATFORM_FILE_PATHS})
            # Find the path which contain the platfom name
            string(FIND ${PLATFORM_FILE} ${TFM_PLATFORM} _PLATFORM_FOUNDED)
            if (_PLATFORM_FOUNDED GREATER 0)
                set(_EXIST_PLATFORM ON)

                # Get the relative path of TFM_PLATFORM
                string(REPLACE "${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target/" "" _TFM_PLATFORM_CACHE_NAME ${PLATFORM_FILE})
                string(REPLACE "/preload.cmake" "" _TFM_PLATFORM_CACHE_NAME ${_TFM_PLATFORM_CACHE_NAME})

                # Set with "FORCE" to change the value from command line
                set(TFM_PLATFORM ${_TFM_PLATFORM_CACHE_NAME} CACHE STRING "Platform to build TF-M for. Must be either a relative path from [TF-M]/platform/ext/target, or an absolute path." FORCE)
                include(${PLATFORM_FILE})
                break()
            endif()
        endforeach()
        math(EXPR _LOOP_COUNT "${_LOOP_COUNT} + 1")
    endwhile()

    if (NOT _EXIST_PLATFORM)
        message(FATAL_ERROR "Platform ${TFM_PLATFORM} is not founded in TF-M")
    endif()
else()
    if (IS_ABSOLUTE "${TFM_PLATFORM}")
        file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target"
            ${TFM_PLATFORM})
        set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an absolute path." FORCE)
    endif()

    # Some compiler flags depend on the CPU / platform config. This include should
    # be run before the toolchain file so the compiler can be configured properly.
    if (NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/platform/ext/target/${TFM_PLATFORM}/preload.cmake)
        Message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
    else()
        include(platform/ext/target/${TFM_PLATFORM}/preload.cmake)
    endif()
endif()
