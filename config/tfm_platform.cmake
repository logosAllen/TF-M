#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(TARGET_PATH "${CMAKE_SOURCE_DIR}/platform/ext/target")

# If TFM_PLATFORM is only a platform name, for example an521,
# ${TARGET_PATH}/${TFM_PLATFORM} is not a directory and it will be searched in
# the list of directories which contain the "preload.cmake". If the plaform
# name exists, TFM_PLATFORM will be set as absolute path.

# If TFM_PLATFORM is a correct relative path, this part will not run. If it is
# incorrect, this part will run but cannot search the target platform.

# If TFM_PLATFORM is an absolute path, this part will run, but TFM_PLATFORM will
# not be changed no matter it is correct or incorrect.
if (NOT IS_DIRECTORY "${TARGET_PATH}/${TFM_PLATFORM}")
    # Get the list of directories which have preload.cmake
    file(GLOB_RECURSE PLATFORMS ${TARGET_PATH} "preload.cmake")

    # Search the list with platform name and store the result in PLATFORMS
    list(FILTER PLATFORMS INCLUDE REGEX "${TFM_PLATFORM}")

    if (PLATFORMS)
        # Get the absolute path of the platform
        get_filename_component(ABSOLUTE_PATH ${PLATFORMS} DIRECTORY)
        set(TFM_PLATFORM ${ABSOLUTE_PATH} CACHE STRING "Target platform set as an absolute path." FORCE)
    else()
        Message(FATAL_ERROR "Platform ${TFM_PLATFORM} is not found in TF-M")
    endif()
endif()

# If TFM_PLATFORM is an absolute path which inputed by developer or transformed
# from platform name by the process above, it will be set as relative path here.
if (IS_ABSOLUTE "${TFM_PLATFORM}")
    file(RELATIVE_PATH TFM_PLATFORM_RELATIVE_PATH ${TARGET_PATH} ${TFM_PLATFORM})
    set(TFM_PLATFORM "${TFM_PLATFORM_RELATIVE_PATH}" CACHE STRING "Target platform set as an relative path." FORCE)
endif()

# Some compiler flags depend on the CPU / platform config. This include should
# be run before the toolchain file so the compiler can be configured properly.
if (NOT EXISTS "${TARGET_PATH}/${TFM_PLATFORM}/preload.cmake" OR NOT EXISTS "${TARGET_PATH}/${TFM_PLATFORM}/CMakeLists.txt")
    Message(FATAL_ERROR "Unsupported TFM_PLATFORM ${TFM_PLATFORM}")
else()
    include(platform/ext/target/${TFM_PLATFORM}/preload.cmake)
endif()
