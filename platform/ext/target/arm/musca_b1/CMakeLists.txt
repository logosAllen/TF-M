#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

#========================= Platform region defs ===============================#

target_include_directories(platform_region_defs
    INTERFACE
        partition
)

#========================= Platform common defs ===============================#

# Specify the location of platform specific build dependencies.
if(SPE_BUILD)
    include(${CMAKE_CURRENT_LIST_DIR}/platform_s.cmake)
endif()

if(NS_BUILD)
    include(${CMAKE_CURRENT_LIST_DIR}/platform_ns.cmake)
endif()

if(BL_BUILD)
    include(${CMAKE_CURRENT_LIST_DIR}/platform_bl.cmake)
endif()
