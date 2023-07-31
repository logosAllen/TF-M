#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (TEST_S_PROF OR TEST_NS_PROF)
    # TFM_PROFILING_TEST is used to enable profiling support in TF-M repo.
    set(TFM_PROFILING_TEST          ON                           CACHE BOOL "Whether to enable Profiling test.")

    # Profiler source can be found from downloaded or local tf-m-tools repo.
    if (NOT TFM_PROF_PATH)
        if (NOT TFM_TOOLS_PATH)
            add_subdirectory(${CMAKE_SOURCE_DIR}/lib/ext/tf-m-tools)
        endif()

        set(TFM_PROF_PATH           "${TFM_TOOLS_PATH}/profiler" CACHE PATH "Profiler tool source path" FORCE)
    endif()
endif()
