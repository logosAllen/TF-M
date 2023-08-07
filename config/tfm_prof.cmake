#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (NOT TFM_PROF_TEST)
    return()
endif()

# Profiler source can be found from downloaded or local tf-m-tools repo.
if (NOT TFM_PROF_PATH)
    if (NOT TFM_TOOLS_PATH)
        add_subdirectory(${CMAKE_SOURCE_DIR}/lib/ext/tf-m-tools)
    endif()

    set(TFM_PROF_PATH "${TFM_TOOLS_PATH}/profiler" CACHE PATH   "Profiler tool source path")
    include(${TFM_PROF_PATH}/tfm_prof_test/config.cmake)
endif()
