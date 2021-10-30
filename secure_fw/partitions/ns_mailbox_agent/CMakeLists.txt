#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (NOT TFM_MULTI_CORE_TOPOLOGY)
    return()
endif()

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

add_library(tfm_psa_rot_partition_ns_mailbox_agent STATIC
)

# The generated sources
target_sources(tfm_psa_rot_partition_ns_mailbox_agent
    PRIVATE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/ns_mailbox_agent/auto_generated/intermedia_ns_mailbox_agent.c
)
target_sources(tfm_partitions
    INTERFACE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/ns_mailbox_agent/auto_generated/load_info_ns_mailbox_agent.c
)

# Set include directory
target_include_directories(tfm_psa_rot_partition_ns_mailbox_agent
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/ns_mailbox_agent
)
target_include_directories(tfm_partitions
    INTERFACE
        ${CMAKE_BINARY_DIR}/generated/secure_fw/partitions/ns_mailbox_agent
)

############################ Partition Defs ####################################

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_psa_rot_partition_ns_mailbox_agent
)

