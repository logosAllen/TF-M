#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(CONFIG_TFM_ENABLE_PROFILING OFF CACHE BOOL "Enable profiling for TF-M")

if(CONFIG_TFM_ENABLE_PROFILING)
    # Profiler source can be found from downloaded or local tf-m-tools repo.
    if(NOT TFM_PROFILING_PATH)
        if (NOT TFM_TOOLS_PATH)
            add_subdirectory(${CMAKE_SOURCE_DIR}/lib/ext/tf-m-tools)
        endif()

        set(TFM_PROFILING_PATH "${TFM_TOOLS_PATH}/profiling" CACHE PATH "Profiler tool source path")
    endif()


    # Secure profiling case runs in secure profiling client partition.
    # The Profiling Log api is implemented by secure patition log interfaces in library tfm_sprt.
    # As CMAKE_BUILD_TYPE has already determined the secure partition log level and
    # the normal build type Release uses SILENCE. Here use 'FORCE' to replace it.
    set(TFM_PARTITION_LOG_LEVEL TFM_PARTITION_LOG_LEVEL_INFO CACHE STRING "Set default Secure Partition log level as INFO level" FORCE)

    # Profiling PSA Client API specific variables
    set(PROF_PSA_CLIENT_API_SP_PATH "${TFM_PROFILING_PATH}/profiling_cases/prof_psa_client_api/partitions")

    # Out-of-tree partition configurations
    list(APPEND TFM_EXTRA_PARTITION_PATHS
        ${PROF_PSA_CLIENT_API_SP_PATH}/prof_server_partition
        ${PROF_PSA_CLIENT_API_SP_PATH}/prof_client_partition
    )

    list(APPEND TFM_EXTRA_MANIFEST_LIST_FILES
        ${PROF_PSA_CLIENT_API_SP_PATH}/prof_psa_client_api_manifest_list.yaml
    )

endif()
