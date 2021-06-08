#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (NOT TFM_PSA_API OR TFM_MULTI_CORE_TOPOLOGY)
    return()
endif()

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

add_library(tfm_app_rot_partition_idle STATIC)

target_sources(tfm_app_rot_partition_idle
    PRIVATE
        idle_partition.c
)

target_link_libraries(tfm_app_rot_partition_idle
    PRIVATE
        platform_s
)

target_sources(tfm_partitions
    INTERFACE
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/load_info_idle_sp.c>
)

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_app_rot_partition_idle
)
