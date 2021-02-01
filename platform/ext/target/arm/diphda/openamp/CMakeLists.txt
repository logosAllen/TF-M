#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(LIBMETAL_DEBUG ON)
set(LIBMETAL_TARGET_NAME "libmetal")
set(LIBMETAL_SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/libmetal-src")
include(BuildLibmetal.cmake)

# Initialize openamp
set(LIBOPENAMP_DEBUG ON)
set(LIBOPENAMP_TARGET_NAME "libopen_amp")
set(LIBOPENAMP_SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/libopenamp-src")
include(BuildOpenAMP.cmake)

add_dependencies(platform_s libmetal)
add_dependencies(platform_s libopen_amp)
target_link_libraries(platform_s
    PUBLIC
        ${CMAKE_CURRENT_BINARY_DIR}/libopen_amp/lib/libopen_amp.a)
target_link_libraries(platform_s
    PUBLIC
        ${CMAKE_CURRENT_BINARY_DIR}/libmetal/lib/libmetal.a)

target_include_directories(platform_s
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/libmetal/lib/include
        ${CMAKE_CURRENT_BINARY_DIR}/libopen_amp/libopen_amp_install/include
)

target_include_directories(platform_s
    PUBLIC
        .
)

target_sources(platform_s
    PRIVATE
        tfm_spe_openamp_platform_interconnect.c
        tfm_spe_dual_core_psa_client_secure_lib.c
        tfm_spe_openamp_interface_impl.c
        platform_spe_dual_core_hal.c
        tfm_spe_psa_client_lib_unordered_map.c
)
