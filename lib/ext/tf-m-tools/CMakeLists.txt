#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# TFM_PROFILING_TEST is used to enable profiling support in TF-M repo.
# When TEST_S_PROF or TEST_NS_PROF is enabled, if TFM_PROF_PATH is not set, download source from tf-m-tools repo.
if (TEST_S_PROF OR TEST_NS_PROF)
    set(TFM_PROFILING_TEST          ON                           CACHE BOOL "Whether to enable Profiling test.")

    if (NOT TFM_PROF_PATH)
        set(TFM_TOOLS_PATH          "DOWNLOAD"                   CACHE PATH "Path to tf-m-tools (or DOWNLOAD to fetch automatically)")
        set(TFM_TOOLS_VERSION       "07e8f21"                    CACHE PATH "The version of tf-m-tools to use")

        fetch_remote_library(
            LIB_NAME                tfm_tools_repo
            LIB_SOURCE_PATH_VAR     TFM_TOOLS_PATH
            LIB_BASE_DIR            "${CMAKE_BINARY_DIR}/lib/ext"
            FETCH_CONTENT_ARGS
                GIT_REPOSITORY      https://git.trustedfirmware.org/TF-M/tf-m-tools.git
                GIT_TAG             ${TFM_TOOLS_VERSION}
                GIT_PROGRESS        TRUE
        )

        set(TFM_PROF_PATH           "${TFM_TOOLS_PATH}/profiler" CACHE PATH "Profiler tool source path" FORCE)
    endif()
endif()
