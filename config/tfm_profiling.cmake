#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(CONFIG_TFM_ENABLE_PROFILING OFF CACHE BOOL "Enable profiling for TF-M")

if(CONFIG_TFM_ENABLE_PROFILING)
    if(NOT TFM_EXTRA_MANIFEST_LIST_FILES OR NOT TFM_EXTRA_PARTITION_PATHS)
        message(FATAL_ERROR "Profiling requires extra out-of-tree build partitions support. Please pass configs by TFM_EXTRA_MANIFEST_LIST_FILES and TFM_EXTRA_PARTITION_PATHS. ")
    endif()

    # Secure profiling case runs in secure profiling client partition.
    # The Profiling Log api is implemented by secure patition log interfaces in library tfm_sprt.
    # As CMAKE_BUILD_TYPE has already determined the secure partition log level and
    # the normal build type Release uses SILENCE. Here use 'FORCE' to replace it.
    set(TFM_PARTITION_LOG_LEVEL TFM_PARTITION_LOG_LEVEL_INFO CACHE STRING "Set default Secure Partition log level as INFO level" FORCE)
endif()
