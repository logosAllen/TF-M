#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)


if(NOT TFM_MULTI_CORE_TOPOLOGY)
    add_library(tfm_app_rot_partition_ns_agent STATIC)

    # It can not be kept if added to tfm_app_rot_partition_ns_agent target
    target_sources(tfm_s
        PRIVATE
            $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/tfm_psa_api_veneers.c>
    )

    target_sources(tfm_app_rot_partition_ns_agent
        PRIVATE
            $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/ns_agent.c>
            $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/intermedia_tfm_ns_agent.c>
    )

    target_link_libraries(tfm_app_rot_partition_ns_agent
        PRIVATE
            platform_s
            tfm_spm
            tfm_secure_api
            psa_interface
    )

    target_link_libraries(tfm_partitions
        INTERFACE
            tfm_app_rot_partition_ns_agent
    )
else()
    target_sources(tfm_spm
        PRIVATE
            $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/intermedia_tfm_ns_agent.c>
    )
endif()

target_sources(tfm_partitions
    INTERFACE
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/load_info_ns_agent.c>
)
